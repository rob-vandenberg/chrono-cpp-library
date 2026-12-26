# Updates

The update of every Chrono program (cpp-application-requirements.md, section 11), in `src/chrono/updates/`. A program
hands in its name, its GitHub repository and its version; nothing in the library names a program.

1. `CUpdateCheck` (`c_update_check.h`) reads GitHub's list of releases and chooses the offer: the newest release above
   the running and the skipped version that carries this copy's package (`-amd64.deb`, `-x86_64.rpm`,
   `-x64-setup.exe`), with GitHub's SHA-256 fingerprint. It needs neither the network nor a window.
2. `CUpdater` (`c_updater.h`) does the work. It knows how this copy was installed: only a copy in
   `/opt/<package>/` with the system's package record can update itself, where `<package>` is the repository's own
   name. It looks on GitHub by itself as Settings says (Daily, Weekly, Monthly, Quarterly or Never; the first look
   ten seconds after the start, then every hour), or when asked. It downloads into the Downloads folder, checks the
   fingerprint, installs through the system's software installer (PackageKit, which asks for the password) and asks
   for the restart. Its three records live in the `QSettings` the program hands in, under `update/`: how often, when
   GitHub last answered, and the skipped version.
3. `CUpdateSteps` (`c_update_steps.h`) follows it, and opens a [dialog box](dialog-box.md) for each step (D-071): Update available (Skip This
   Update; Update, Close), Downloading update (Stop), Update downloaded (Install, Close), Installing update (Cancel, with a busy progress bar) and
   Update complete (Restart, Later). The box of the next step takes the place of the one before it, and has the keyboard only when that one had
   it. Cancel is gray while the system's installer can't be stopped any more, which it says with its property AllowCancel, and after a click it
   refused. Stop and Cancel each say what happened in a box of their own. After Later, any later check, by hand or
   automatic, brings Update complete back. It also brings every offer forward (`offerWhenFound`) and serves the About box's Check for Update (`serve`).
4. The General section (`CGeneralSection`) shows Check for updates before Factory reset when
   `CGeneralProgram::updater()` returns the updater: the list of how often, Check Now and its answer. The choice is
   one of the section's values: Apply keeps it, Cancel puts it back, Restore Defaults sets Daily. A program that
   exports its General values adds `Values::howOften` to its `write` and `read`.

```cpp
// The QSettings must outlive the updater.
auto *updater = new CUpdater({"Chrono Example", "owner/chrono-example", "1.0.0"}, settings, mainWindow);
auto *steps = new CUpdateSteps(*updater, mainWindow);
steps->offerWhenFound();
steps->serve(aboutBox);  // for each About box the program opens
QObject::connect(updater, &CUpdater::restartRequested, mainWindow, [=] {
    // The program stops its busy work and keeps what must not be lost, then:
    CProgramRestart::ask({}, updater->installedProgramFile());
    QApplication::quit();  // main() calls CProgramRestart::run() last
});
updater->startAutomaticChecks();
```

The restart starts the installed program file, because the install has replaced the file this copy runs from.
The tests never reach the network or install anything: `answerForTests`, `setInstallKindForTests`,
`installKindAskedForTests`, `installKindAnsweredForTests`, `checkAutomaticallyForTests`, `downloadingForTests`, `downloadFailedForTests`,
`downloadedForTests`, `installingForTests`, `installerAllowsCancelForTests`, `installAnsweredForTests` and `installCancelledForTests` stand in for GitHub, the package records, the timer and the
installer.

## What the package needs

The update reaches GitHub over HTTPS. Qt does that with its TLS plugin, which loads OpenSSL when the program runs, and
checks GitHub's certificate against the system's certificates. So a program's package carries the TLS plugins and
requires the certificates and OpenSSL:

1. `packaging/builder/build_in_container.sh`, beside the other `copy_plugins` lines:

   ```bash
   copy_plugins tls '*.so'
   ```

2. `packaging/nfpm.yaml`, in the `depends` of the `.deb`:

   ```yaml
         - ca-certificates
         - libssl3 | libssl3t64
   ```

3. `packaging/nfpm.yaml`, in the `depends` of the `.rpm`:

   ```yaml
         - ca-certificates
         - libssl.so.3()(64bit)
   ```

Without them the check answers that GitHub cannot be reached, on every computer.
