# YARNLYTICS v4 — local API prototype
Preserves v3 CLI and original database. New C++ API uses Boost.Asio/Beast/JSON and SQLite. Run only on localhost; no authentication or production hardening. Back up database before replacing files. Existing v3 database can be passed as first argument. API expects v3 schema.

Windows PowerShell from extracted folder (fresh build directory):
```
$cmake = 'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
& $cmake -S . -B build-v4 -A x64 '-DCMAKE_TOOLCHAIN_FILE=C:/Program Files/Microsoft Visual Studio/18/Community/VC/vcpkg/scripts/buildsystems/vcpkg.cmake'
& $cmake --build build-v4 --config Release
.\build-v4\Release\YarnlyticsAPI.exe
```
New Boost dependencies are installed by vcpkg. Windows build not verified. Linux: `cmake -S . -B build && cmake --build build` with Boost headers and SQLite development package installed. Run `python test_backend.py build/Yarnlytics` and `python test_api.py build/YarnlyticsAPI`.

All API routes use POST JSON at http://127.0.0.1:8080. Example PowerShell:
```
Invoke-RestMethod -Method Post -Uri http://127.0.0.1:8080/reverse -ContentType application/json -Body '{"material":"Cotton","thickness":"DK","grams":100}'
```
See test_api.py for exact payloads. Routes: /swatch, /pattern, /reverse, /stash, /stash/add, /stash/use, /history, /feedback, /analytics, /reference/add, /benchmark. Dimensions metric cm or imperial inches for estimates; weights g or oz respectively; skein metres always metres. Reverse and measured references metric only. Colours share the same skein specification and price. /reference/add accepts user-supplied measured data with provenance; it does not verify provenance independently. Knitting requires compatible measured references. API feedback records actual consumption but does not automatically promote it to a reference; v3 CLI retains its original consent workflow. API model selected on original-record leave-one-out error, not independent validation; reference spread is not calibrated confidence. Reverse resizing assumes uniform density and proportional dimensions; greedy combination is not globally optimal. No new real observations fabricated. Browser frontend and same-origin serving/CORS not implemented. CLI still uses v3 predictor. Existing source is included by API for database helpers, not fully modularized. Tests are finite, not a guarantee of correctness.

## V5 website
Extract into a separate folder. Stop the old V4 server with Ctrl+C. From the V5 project root use the same CMake commands above (replace build-v4 with build), then run .\build\Release\YarnlyticsAPI.exe and open http://127.0.0.1:8080/ in your browser. Keep the terminal open. The website is served by C++ on the same origin. Google Fonts require internet; fallback fonts work offline. Existing greedy combination logic is retained for now. Browser UI supports manual reverse planning for one compatible yarn category at a time. Feedback does not automatically train the predictor. Windows and visual browser testing pending. Do not expose this local server publicly.

## V6 upgrade and verification
- API reverse planning now uses bounded subset-sum (up to 20,000 capacity bins, one use per reference). Conservative rounding prevents over-allocation; this is approximate and does not guarantee the continuous optimum. Legacy console behavior remains unchanged.
- Query strings are stripped before route matching; favicon served locally. Frontend uses offline font fallbacks rather than blocking on external Google Fonts. Approved font files are not bundled; install locally if desired.
- Stronger homepage motion, animated utilization counter, stitched outlines, responsive adjustments, keyboard focus and reduced-motion support. Browser visual acceptance is pending.
- Original database copied unchanged. Tests use temporary copies. Simulated reference data is not real-world validation. No new measured records fabricated.
- Linux CMake build and backend/API suites passed. Browser automation was blocked by environment policy; run `python test_browser.py <absolute API executable path>` with Playwright and Chromium installed on a permitted machine. Windows build and visual verification remain pending.

### Windows launch (PowerShell, from extracted project folder)
```powershell
$vs = "C:\Program Files\Microsoft Visual Studio\18\Community"
$cmake = Join-Path $vs "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
$tc = Join-Path $vs "VC\vcpkg\scripts\buildsystems\vcpkg.cmake"
& $cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$tc"
& $cmake --build build --config Release
.\build\Release\YarnlyticsAPI.exe
```
Open http://127.0.0.1:8080/ manually. Keep terminal open. Stop previous server first. Adjust Visual Studio path if necessary. Back up your live database before replacing anything.

## V7 release candidate
Stop old servers. Extract the entire V7 folder. From PowerShell in that folder run `powershell -ExecutionPolicy Bypass -File .\Launch_YARNLYTICS.ps1`. Open the plain localhost URL only after API ready. Footer must read V7. Motion toggle cycles auto/on/off; on explicitly enables animation even if OS prefers reduced motion. Native cursor remains in inputs and on touch. V7 adds multi-section swatch/reference estimation, multi-colour inventory allocation, separate compatible-material project collections, stash editing and depletion history, project journal, palette and substitution tools, instructions and About. The migration adds tables and triggers without replacing original reference data. Back up live database before replacing the bundled database with your own. Multi-yarn planner does not generate mixed-fiber garment patterns; it allocates matching fiber/weight and offers separate pieces for other types. Each estimator section rounds independently. No AI pattern import or 3D try-on. Original simulated records are not independent accuracy evidence. Browser navigation was blocked by environment policy; Windows and visual acceptance remain pending.
