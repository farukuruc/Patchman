impl UiState {
    fn change_mode(&self, mode: &str) -> Result<(), String> {
        if mode != "classic" && mode != "precise" { return Err("Invalid PEQ design".into()); }
        if !self.backend_ready() { return Err("PEQ backend unavailable".into()); }
        let selection = self.selection();
        let body = if selection == "off" { None } else {
            if !valid_profile_name(&selection) { return Err("Invalid active profile".into()); }
            let p = read_profile(&self.directory.join(&selection))?;
            Some(render_design(&p, mode)?)
        };
        let file = self.runtime.join("peq-design.txt");
        let previous = match fs::read(&file) {
            Ok(b) => Some(b), Err(e) if e.kind() == io::ErrorKind::NotFound => None,
            Err(e) => return Err(e.to_string()),
        };
        atomic_text(&file, &format!("{mode}\n"))?;
        let result = match body { Some(text) => write_control_text(&text, &self.control()), None => disable(&self.control()) };
        if let Err(error) = result {
            let restored = match previous {
                Some(bytes) => String::from_utf8(bytes).map_err(|e| e.to_string()).and_then(|s| atomic_text(&file, &s)),
                None => fs::remove_file(&file).map_err(|e| e.to_string()),
            };
            return Err(format!("Cannot apply design: {error}; previous setting restored: {}",restored.is_ok()));
        }
        Ok(())
    }
}

#[cfg(test)]
mod design_tests {
    use super::*;
    fn fixture() -> UiState {
        let root = env::temp_dir().join(format!("peq-design-test-{}",std::process::id()));
        let state = UiState { directory: root.join("PEQ"), runtime: root.join("runtime") };
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(&state.directory).unwrap();fs::create_dir_all(&state.runtime).unwrap();
        fs::write(state.runtime.join("cinder_mono_shim"),"alive\n").unwrap();
        fs::write(state.directory.join("active.txt"),"Test.txt\n").unwrap();
        fs::write(state.directory.join("Test.txt"),"Preamp: -5 dB\nFilter 1: ON PK Fc 12000 Hz Gain 4 dB Q 2\n").unwrap();
        state
    }
    #[test]
    fn precise_mode_recompiles_and_classic_restores_exact_control() {
        let s=fixture();s.change("Test.txt").unwrap();let classic=fs::read(s.control()).unwrap();
        s.change_mode("precise").unwrap();assert_ne!(classic,fs::read(s.control()).unwrap());
        assert_eq!(design_mode(&s.control()).unwrap(),"precise");
        s.change("Test.txt").unwrap();let precise=fs::read(s.control()).unwrap();
        s.change_mode("precise").unwrap();assert_eq!(precise,fs::read(s.control()).unwrap());
        s.change_mode("classic").unwrap();assert_eq!(classic,fs::read(s.control()).unwrap());
        assert!(s.change_mode("other").is_err());assert_eq!(classic,fs::read(s.control()).unwrap());
        // A broken profile must not save a new mode or replace working audio.
        let file=s.directory.join("Test.txt");let original=fs::read(&file).unwrap();
        fs::write(&file,"Filter 1: ON PK Fc 12000 Hz Gain NaN dB Q 2\n").unwrap();
        assert!(s.change_mode("precise").is_err());
        assert_eq!(design_mode(&s.control()).unwrap(),"classic");
        assert_eq!(classic,fs::read(s.control()).unwrap());
        fs::write(file,original).unwrap();
        s.change("off").unwrap();s.change_mode("precise").unwrap();assert!(!s.control().exists());
        assert_eq!(s.selection(),"off");
        fs::remove_dir_all(s.directory.parent().unwrap()).unwrap();
    }
}
