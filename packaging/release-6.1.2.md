NavAlm 6.1.2 makes **`make all` build every native program**: the CLI/terminal/web executable, book builder and FLTK desktop. Plain `make` uses the same target. On macOS it also refreshes `NAVALM.app`, so the bundle stays current with the source.

Individual targets (`make navalm`, `make navalm-book`, `make desktop`, `make desktop-app`) remain available. Install FLTK or run `make fltk-deps` once before building all interfaces. Mac and Linux CI now build through `make all`.

Includes updated macOS arm64 and portable Windows x64 downloads, retaining the bold UPS center latitude line from 6.1.1.
