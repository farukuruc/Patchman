#!/usr/bin/env bash
set -euo pipefail
HERE="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$(mktemp -d /tmp/patchman-v2-source.XXXXXX)"
cleanup(){ case "$BUILD" in /tmp/patchman-v2-source.*) rm -rf -- "$BUILD" ;; esac; }
trap cleanup EXIT
python3 "$HERE/tools/check-source.py"
V="$HERE/third_party/fluideq/native/dsp-core"
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I"$V/include" "$HERE/src/precise/design.cpp" "$V/src/biquad.cpp" "$V/src/biquad_matched.cpp" -o "$BUILD/sony-peq-design"
export CARGO_MANIFEST_DIR="$HERE/third_party/cinder/player/cinder-ui"
python3 - "$HERE" "$BUILD" <<'PY'
import pathlib,sys
h,b=map(pathlib.Path,sys.argv[1:])
common='#[allow(dead_code)]\n#[path=r#"'+(h/'third_party/cinder/player/cinder-ui/src/hp_eq.rs').as_posix()+'"#]\nmod hp_eq;\n'
include=lambda n:'include!(r#"'+(h/'src/peq'/n).as_posix()+'"#);\n'
(b/'profile.rs').write_text(common+include('profile-main.rs')+include('design-core.rs'),encoding='utf-8')
(b/'ui.rs').write_text(common+'#[allow(dead_code)]\nmod profile { use crate::hp_eq;\n'+''.join(include(n) for n in ['profile-main.rs','design-core.rs','ui-core.rs','ui-mode.rs'])+'}\nfn main(){profile::ui_main();}\n',encoding='utf-8')
PY
for part in profile ui; do
    rustc --edition=2021 --test "$BUILD/$part.rs" -o "$BUILD/$part-tests"
    "$BUILD/$part-tests"
done
for f in "$HERE"/src/runtime/*.sh "$HERE"/src/installer/*.sh; do sh -n "$f"; done
echo 'PASS current v2 source checks; no device writes'
