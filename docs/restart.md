# Restart

`CProgramRestart` (`src/chrono/program_restart/c_program_restart.h`) starts the program again after it has ended, for
example after a factory reset or a change of language.

```cpp
CProgramRestart::ask({settingsFile});   // while the QApplication lives; deletes these files first
// ... the program closes its windows; then, last in main():
const int result = QApplication::exec();
CProgramRestart::run();
return result;
```

`run()` is called when the event loop has ended and the windows and settings are gone, so nothing writes a setting
back. It deletes the files (skipping one that cannot be deleted) and starts the program once the old process is gone,
or after 30 seconds. After an update, `ask({}, updater->installedProgramFile())` starts the installed program
file instead of the one that ran (docs/updates.md). `setStarter()` lets a test see the start instead of a new process.
