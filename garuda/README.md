# G.A.R.U.D.A.

**Ground-link Automated Receiver & Unified Data Analyzer**

A browser based ground station for receiving CubeSat telemetry, running guided bench checks, and exporting test results.

## Run the site

1. Serve this folder from a local static server, or publish it with GitHub Pages. Opening pages through `file://` is not suitable for Web Serial; the browser requires a secure context such as HTTPS or localhost.
2. Open `index.html`, choose **CubeSat Testing Lab** or **CubeSat Telemetry**, and enter the mission details used in exports.
3. Connect the board from Chrome or Edge on a desktop computer. Choose the same baud rate configured in the firmware (default 115200).

## Serial connection

Both pages use the browser Web Serial API. They request 8 data bits, no parity, one stop bit, and the selected baud rate. On connection they try DTR on and RTS off; on clean disconnect they try to lower both lines. USB bridges that do not expose these signals are supported.

Only one application can generally own a serial port at a time. Close Arduino IDE Serial Monitor, other terminal programs, and earlier browser tabs before connecting. If the picker opens but the port fails, check the selected device, baud rate, USB data cable, board power, and browser permission. Noisy sensor signals, grounding, isolation, pull-downs, and UART contention depend on the actual board schematic and firmware; the website cannot correct electrical faults. Keep the USB ground and sensor power arrangement consistent with the board design, and consult its electrical documentation before adding isolation or pull-down components.

Telemetry is one JSON or CSV line per packet. JSON fields include `temp, hum, ax, ay, az, gx, gy, gz, mx, my, mz, hdg, alt, lat, lon, batt, wheel, rssi, snr, gps_fix`. The lab can send line commands such as `CMD LED_ON` and expects a JSON acknowledgement such as `{"ack":"LED_ON","ok":true}`.

## GitHub Pages deployment

All local image, stylesheet, script, and page links are relative, which supports repository subpaths. The repository includes `.nojekyll` already. Keep filename capitalization consistent when adding assets; GitHub Pages runs on a case sensitive filesystem. Third party fonts and chart/export libraries currently load from CDNs, so those features need internet access.

For a new repository, run these commands from this folder after creating an empty GitHub repository:

```powershell
git init
git add .
git commit -m "Prepare GARUDA site"
git branch -M main
git remote add origin https://github.com/USERNAME/REPOSITORY.git
git push -u origin main
```

Then open **Settings → Pages**, select **Deploy from a branch**, choose `main` and `/(root)`, and save. For updates, run `git add .`, `git commit -m "Describe the update"`, and `git push`.

## Source files

| File | Purpose |
| --- | --- |
| `index.html` | Entry and mission details form |
| `testing-lab.html` | Sensor checklist, calibration, wheel checks, and reports |
| `telemetry.html` | Live stream, practice simulator, charts, map, alerts, and exports |
| `assets/garuda.css` | Shared theme and controls |
| `assets/garuda.js` | Mission details and export helpers |
| `assets/logo-dark.webp`, `assets/logo-light.webp` | Theme-specific logo images |
| `.nojekyll` | Prevents GitHub Pages from applying Jekyll processing |

## Design asset maintenance

The repository currently contains WebP logos and no layered GIMP source. To maintain an editable source, open the original logo artwork in GIMP, preserve text, shapes, and backgrounds on separate named layers, and save the master as `assets/garuda-logo.xcf`. Export the light and dark variants to the existing `logo-light.webp` and `logo-dark.webp` paths (or update the relative HTML paths if formats change). Keep the editable XCF and exported assets together in the repository.

## Windows application packaging

This checkout is a static website; it has no Electron main process, preload bridge, dependency manifest, or desktop application entry point. An Electron EXE cannot be built from the current files by adding an `electron-builder` command alone. To produce a Windows application, first create and review an Electron shell that loads these pages and implements serial access in its main process/preload, then add Electron and electron-builder dependencies and a Windows target. Once that desktop entry point exists, the conventional scripts are `electron .` for development and `electron-builder --win nsis` for a Windows installer. Keep build output in `dist/`; do not commit generated installers.

## Verification checklist

- Confirm the welcome page opens and both destinations work under the repository subpath URL.
- Confirm logos and shared CSS load on the Pages URL (including capitalization).
- In Chrome or Edge, close Arduino Serial Monitor, connect the board, verify packets update, then unplug it and confirm the page returns to practice/waiting state without reloading.
- Run a lab check and export CSV/JSON; confirm the readings and mission metadata are present.
- Open the XCF in GIMP and confirm its layers remain editable; re-export both logo variants.
- For a future Electron build, run the packaged installer on a clean Windows account and verify USB connect, disconnect, and file exports.

## Privacy and limits

Mission details are stored in browser local storage and included in downloads. The pages do not send this information to a project server. Chart, spreadsheet, PDF export, and font libraries are loaded from external CDNs. Calibration results are guided checks, not certified instrument calibration.
