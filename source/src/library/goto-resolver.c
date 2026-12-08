#define _GNU_SOURCE
#include <sqlite3.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <sys/inotify.h>
#include <time.h>

static void string(FILE *f,const char *s){
 fputc('"',f);if(s)for(const unsigned char *p=(const unsigned char*)s;*p;p++){
  if(*p=='"'||*p=='\\'){fputc('\\',f);fputc(*p,f);}
  else if(*p<32)fprintf(f,"\\u%04x",*p);else fputc(*p,f);
 }fputc('"',f);
}
static int id_parse(const char *s,uint32_t *out){
 if(!s||!*s)return 0;uint64_t n=0;
 for(;*s;s++){if(*s<'0'||*s>'9')return 0;n=n*10+(unsigned)(*s-'0');if(n>UINT32_MAX)return 0;}
 if(!n)return 0;*out=(uint32_t)n;return 1;
}
static int expired(void *p){struct timespec n;clock_gettime(CLOCK_MONOTONIC,&n);return n.tv_sec-*(time_t*)p>=2;}
static int key(sqlite3_int64 n){return n>0&&n<=16777215;}
static int target(FILE *out,const char *path,const char *text,const char *request,const char *title,const char *artist,const char *album){
 sqlite3 *db=NULL;sqlite3_stmt *st=NULL;uint32_t id=0;int ok=0;
 const char *error="Invalid native track ID";struct timespec started;clock_gettime(CLOCK_MONOTONIC,&started);
 fputs("{\"version\":2,\"requestId\":",out);string(out,request);fputs(",\"entryId\":",out);string(out,text);
 if(!id_parse(text,&id))goto done;
 error="Library metadata unavailable";
 if(sqlite3_open_v2(path,&db,SQLITE_OPEN_READONLY|SQLITE_OPEN_NOMUTEX,NULL)!=SQLITE_OK)goto done;
 sqlite3_busy_timeout(db,150);sqlite3_progress_handler(db,10000,expired,&started.tv_sec);
 int playlist=(id>>28)==3;
 const char *columns="SELECT ob.object_id,ob.album_id,al.value,ob.albumartist_id,aa.value,ar.value,ob.title FROM object_body ob LEFT JOIN albums al ON al.id=ob.album_id LEFT JOIN albumartists aa ON aa.id=ob.albumartist_id LEFT JOIN artists ar ON ar.id=ob.artist_id ";
 const char *where=playlist?"WHERE ob.media_type=1 AND ob.title=?1 COLLATE BINARY AND ar.value=?2 COLLATE BINARY AND al.value=?3 COLLATE BINARY LIMIT 2":"WHERE ob.media_type=1 AND ob.object_id IN (?1,?2) ORDER BY ob.object_id";
 char sql[1024];snprintf(sql,sizeof sql,"%s%s",columns,where);
 if(playlist&&(!title||!*title||!artist||!*artist||!album||!*album)){error="Playlist track metadata is required";goto done;}
 if(sqlite3_prepare_v2(db,sql,-1,&st,NULL)!=SQLITE_OK)goto done;
 if(playlist){
  sqlite3_bind_text(st,1,title,-1,SQLITE_STATIC);sqlite3_bind_text(st,2,artist,-1,SQLITE_STATIC);sqlite3_bind_text(st,3,album,-1,SQLITE_STATIC);
 }else{
  uint32_t candidate=(id>>28)==1?id&0x0fffffffu:id;
  sqlite3_bind_int64(st,1,id);sqlite3_bind_int64(st,2,candidate);
 }
 int rc=sqlite3_step(st);
 if(rc!=SQLITE_ROW){error=rc==SQLITE_DONE?(playlist?"Playlist track metadata not found in Sony library":"Native track ID not found in Sony library"):"Library query failed";goto done;}
 sqlite3_int64 object=sqlite3_column_int64(st,0),album_id=sqlite3_column_int64(st,1),artist_id=sqlite3_column_int64(st,3);
 const char *fields[4]={(const char*)sqlite3_column_text(st,2),(const char*)sqlite3_column_text(st,4),(const char*)sqlite3_column_text(st,5),(const char*)sqlite3_column_text(st,6)};
 char *copy[4]={NULL,NULL,NULL,NULL};int bad=0;
 for(int i=0;i<4;i++){
  if(!fields[i]||!*fields[i]||strlen(fields[i])>4096){bad=1;break;}
  copy[i]=strdup(fields[i]);if(!copy[i]){bad=1;break;}
 }
 error="Album or artist tag unavailable";
 if(playlist&&(!key(album_id)||!key(artist_id)||object<=0||object>=268435456)){bad=1;error="Unsupported native library identity";}
 if(!bad){
  rc=sqlite3_step(st);
  if(rc!=SQLITE_DONE){bad=1;error=rc==SQLITE_ROW?(playlist?"Ambiguous playlist track metadata":"Ambiguous native ID candidates"):"Library query failed";}
 }
 if(!bad){
  fprintf(out,",\"objectId\":%lld,\"resolution\":",(long long)object);
  string(out,playlist?"playlist-metadata-exact":object==id?"exact":"native-type-0x1-candidate");
  fprintf(out,",\"requiresIdentityVerification\":%s",playlist||object!=id?"true":"false");
  if(playlist)fprintf(out,",\"nativeTrackId\":%llu",(unsigned long long)(268435456+object));
  fprintf(out,",\"albumId\":%lld,\"album\":",(long long)album_id);string(out,copy[0]);
  fprintf(out,",\"albumArtistId\":%lld,\"albumArtist\":",(long long)artist_id);string(out,copy[1]);
  fputs(",\"trackArtist\":",out);string(out,copy[2]);fputs(",\"title\":",out);string(out,copy[3]);ok=1;error="";
 }
 for(int i=0;i<4;i++)free(copy[i]);
done:
 fprintf(out,",\"ok\":%s,\"error\":",ok?"true":"false");string(out,error);fputs("}\n",out);
 if(st)sqlite3_finalize(st);if(db)sqlite3_close(db);return ok?0:1;
}
static int path(char *out,size_t n,const char *dir,const char *name){return snprintf(out,n,"%s/%s",dir,name)<(int)n;}
static int save(const char *dir,const char *name,const char *body,size_t n){
 char dest[4096],temp[4096];if(!path(dest,sizeof dest,dir,name)||snprintf(temp,sizeof temp,"%s.new",dest)>=(int)sizeof temp)return -1;
 int fd=open(temp,O_WRONLY|O_CREAT|O_TRUNC|O_CLOEXEC|O_NOFOLLOW,0600);if(fd<0)return -1;
 struct stat st;int bad=fstat(fd,&st)||!S_ISREG(st.st_mode);size_t at=0;
 while(!bad&&at<n){ssize_t k=write(fd,body+at,n-at);if(k<=0)bad=1;else at+=(size_t)k;}
 if(fchmod(fd,0666))bad=1;if(close(fd))bad=1;if(bad||rename(temp,dest)){unlink(temp);return -1;}return 0;
}
static int hex(char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;}
static int decode(char *text){
 char *out=text;size_t n=0;
 for(char *p=text;*p;p++){
  unsigned char c=(unsigned char)*p;
  if(c=='%'){if(!p[1]||!p[2]||hex(p[1])<0||hex(p[2])<0)return 0;c=(unsigned char)(hex(p[1])*16+hex(p[2]));p+=2;}
  if(!c||++n>4096)return 0;*out++=(char)c;
 }*out=0;return 1;
}
static void respond(const char *db,const char *dir){
 char file[4096],body[40000];if(!path(file,sizeof file,dir,"goto-target-command"))return;
 int fd=open(file,O_RDONLY|O_CLOEXEC|O_NOFOLLOW);if(fd<0)return;struct stat st;
 if(fstat(fd,&st)||!S_ISREG(st.st_mode)||st.st_size<3||st.st_size>=(off_t)sizeof body){close(fd);return;}
 size_t at=0;while(at<(size_t)st.st_size){ssize_t n=read(fd,body+at,(size_t)st.st_size-at);if(n<=0)break;at+=(size_t)n;}close(fd);
 if(at!=(size_t)st.st_size||memchr(body,0,at))return;body[at]=0;
 char *parts[6]={0};unsigned count=0;char *start=body;
 for(char *p=body;;p++)if(*p=='\n'||!*p){char c=*p;*p=0;if(count>=6)return;parts[count++]=start;if(!c)break;start=p+1;}
 if(count<2||!parts[0][0]||strlen(parts[0])>96)return;
 for(const char *p=parts[0];*p;p++)if(!((*p>='a'&&*p<='z')||(*p>='A'&&*p<='Z')||(*p>='0'&&*p<='9')||*p=='-'))return;
 if(count>2&&(count!=5||!decode(parts[2])||!decode(parts[3])||!decode(parts[4])))return;
 char *json=NULL;size_t size=0;FILE *out=open_memstream(&json,&size);if(!out)return;
 target(out,db,parts[1],parts[0],count==5?parts[2]:NULL,count==5?parts[3]:NULL,count==5?parts[4]:NULL);
 int bad=ferror(out);if(fclose(out))bad=1;
 if(!bad){save(dir,"goto-target.json",json,size);if(parts[0][0]=='n')save(dir,"goto-target-navigation.json",json,size);}
 free(json);
}
int main(int argc,char **argv){
 if((argc==4||argc==7)&&!strcmp(argv[1],"once"))return target(stdout,argv[2],argv[3],"once",argc==7?argv[4]:NULL,argc==7?argv[5]:NULL,argc==7?argv[6]:NULL);
 if(argc!=4||strcmp(argv[1],"serve")){fprintf(stderr,"usage: goto-target once DB ID [TITLE ARTIST ALBUM] | serve DB RUNTIME\n");return 2;}
 char lock[4096];if(!path(lock,sizeof lock,argv[3],"goto-target.lock"))return 1;
 int held=open(lock,O_WRONLY|O_CREAT|O_CLOEXEC|O_NOFOLLOW,0600);if(held<0||flock(held,LOCK_EX|LOCK_NB))return 1;
 int watch=inotify_init1(IN_CLOEXEC);if(watch<0)return 1;
 if(inotify_add_watch(watch,argv[3],IN_CLOSE_WRITE|IN_MOVED_TO|IN_DELETE_SELF)<0)return 1;
 fprintf(stderr,"GoTo resolver ready\n");fflush(stderr);
 union{char data[4096];struct inotify_event aligned;}buffer;
 for(;;){ssize_t n=read(watch,buffer.data,sizeof buffer.data);if(n<0){if(errno==EINTR)continue;break;}int pending=0;
  for(size_t pos=0;pos<(size_t)n;){struct inotify_event *e=(void*)(buffer.data+pos);if(e->mask&(IN_DELETE_SELF|IN_IGNORED))return 0;if(e->len&&!strcmp(e->name,"goto-target-command"))pending=1;pos+=sizeof *e+e->len;}
  if(pending)respond(argv[2],argv[3]);
 }
 close(watch);close(held);return 0;
}
