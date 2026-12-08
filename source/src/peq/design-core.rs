// Additions to the Cinder-derived profile wrapper. Retain its upstream notice.
fn design_mode(output: &Path) -> Result<String, String> {
    let path = output.parent().ok_or("control directory missing")?.join("peq-design.txt");
    let mut value = String::new();
    match File::open(path) {
        Ok(file) => { file.take(32).read_to_string(&mut value).map_err(|e| e.to_string())?; }
        Err(e) if e.kind() == io::ErrorKind::NotFound => return Ok("classic".into()),
        Err(e) => return Err(format!("Cannot read PEQ design: {e}")),
    }
    match value.as_str() {
        "classic\n" => Ok("classic".into()),
        "precise\n" => Ok("precise".into()),
        _ => Err("Invalid PEQ design; select Classic or Precise again".into()),
    }
}

fn render_design(profile: &hp_eq::Profile, mode: &str) -> Result<String, String> {
    if mode == "classic" { return Ok(hp_eq::control(profile)); }
    if mode != "precise" { return Err("Invalid PEQ design".into()); }
    use std::process::{Command, Stdio};
    let helper = env::current_exe().map_err(|e| e.to_string())?.with_file_name("sony-peq-design");
    let mut input = format!("preamp {}\n", profile.preamp_db);
    for f in &profile.filters {
        let kind = match f.kind { hp_eq::Kind::Peak => "PK", hp_eq::Kind::LowShelf => "LSC", hp_eq::Kind::HighShelf => "HSC" };
        input.push_str(&format!("{kind} {} {} {}\n",f.hz,f.db,f.q));
    }
    let mut child = Command::new(helper).stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::null())
        .spawn().map_err(|e| format!("Precise helper unavailable: {e}"))?;
    let write = child.stdin.take().ok_or("No helper input")?.write_all(input.as_bytes());
    if let Err(e) = write { let _ = child.kill(); let _ = child.wait(); return Err(e.to_string()); }
    let result = child.wait_with_output().map_err(|e| e.to_string())?;
    if !result.status.success() { return Err("Precise design failed; current sound is kept".into()); }
    if result.stdout.len() > 24575 { return Err("Precise output too large".into()); }
    let text = String::from_utf8(result.stdout).map_err(|e| e.to_string())?;
    // Validate the complete nine-rate output before activating any coefficients.
    let mut rates = Vec::new();
    for line in text.lines() {
        let mut fields = line.split_whitespace();
        let rate: u32 = fields.next().ok_or("Missing rate")?.parse().map_err(|_| "Invalid rate")?;
        let values = fields.map(|s| s.parse::<f64>().map_err(|_| "Invalid coefficient")).collect::<Result<Vec<_>,_>>()?;
        let count = profile.filters.iter().filter(|f| f.hz < 0.45 * rate as f64).count();
        if count == 0 || values.len() != count * 5 { return Err("Precise filter count mismatch".into()); }
        for k in values.chunks_exact(5) {
            if k.iter().any(|v| !v.is_finite() || v.abs() >= 1e6) || k[4].abs() >= 1.0 || k[3].abs() >= 1.0 - k[4] {
                return Err("Unstable Precise coefficient".into());
            }
        }
        rates.push(rate);
    }
    if rates != hp_eq::RATES { return Err("Precise sample-rate list mismatch".into()); }
    Ok(text)
}
