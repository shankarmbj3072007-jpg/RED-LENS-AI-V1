# RED LENS AI — Combined Project

This folder combines the two uploaded RED LENS AI projects.

## What was combined

- `index.html` — main application interface and workflow from the second ZIP
- `style.css` — separate stylesheet extracted from the original HTML (Home, Patient Details, Image Analysis, Hardware/Hb Reading, Final Result, History, Settings).
- `backend/` — FastAPI backend, AI agent, chatbot, and database modules from the first ZIP.
- `supabase_schema.sql` — Supabase patient and screening tables with Row Level Security.
- `esp32_red_lens_firmware.ino` — ESP32 WebSocket prototype firmware.
- `backend/.env.example` — backend configuration template. No private `.env` file or API key was copied.

## Run the front end

1. Extract this ZIP.
2. Open the `RED_LENS_AI_COMBINED` folder in VS Code.
3. Install the VS Code extension **Live Server**.
4. Right-click `index.html` → **Open with Live Server**.

## Set up Supabase

1. Create a Supabase project.
2. Open **SQL Editor** in Supabase.
3. Paste and run `supabase_schema.sql`.
4. In the app's Settings page, enter the Supabase Project URL and anon/public key if prompted.
5. Use only the anon/public key in browser code. Never put the `service_role` key in `index.html`.

## Run the optional FastAPI backend

Open a terminal in this project folder:

```bash
cd backend
python -m venv .venv
```

Windows PowerShell:
```powershell
.venv\Scripts\Activate.ps1
```

Install dependencies and start the API:
```bash
pip install -r requirements.txt
uvicorn main:app --reload --host 127.0.0.1 --port 8000
```

Check the API at `http://127.0.0.1:8000/api/health` and API docs at
`http://127.0.0.1:8000/docs`.

If using AI features, copy `.env.example` to `.env` inside `backend/` and add your own API key.
Do not share or upload the `.env` file.

## ESP32 prototype

1. Open `esp32_red_lens_firmware.ino` in Arduino IDE.
2. Install the **WebSockets** and **ArduinoJson** libraries.
3. Enter your Wi-Fi name and password in the firmware.
4. Upload to the ESP32 and open Serial Monitor at 115200 baud.
5. Connect from the app using the WebSocket address printed by the firmware (port 81).

## Important integration note

The two original projects used different front-end structures. This combined package uses the second project's
`index.html` as the primary UI and preserves the first project's FastAPI backend as a separate service.
The backend is included and can be run independently; its endpoints are not automatically wired into the
new front end unless you configure the front end to call them. Supabase setup is also a separate step.

## Medical / prototype safety

This is a development prototype, not a validated medical device. Image-based pallor checks and prototype
optical Hb estimates must not be presented as a confirmed haemoglobin diagnosis. Calibrate hardware against
certified laboratory CBC results and obtain appropriate clinical validation before any real-world screening.
Do not use prototype results to make treatment decisions.

## Merge notes (RedLens2 report format)

This package is the combined project with the **final report reformatted to the RedLens2 layout**:

- Header with the RED LENS AI brand, report ID, date/time, and patient ID.
- Section bars: Patient information, Screening summary, Non-invasive image assessment, Hb three-reading check, Screening result, Result comparison, Screening history, Recommendation, Screening method, Medical disclaimer, Report verification.
- Colour-coded result box (green / amber / red) based on the Hb screening flag.
- Signature and verification block, prototype notice, and footer.

Changes in `index.html`:

- The jsPDF library and its CDN script were removed.
- **PRINT / SAVE REPORT (PDF)** opens the print dialog. Choose "Save as PDF".
- **Download Report (HTML)** saves a standalone, styled HTML copy of the report.
- The report is rendered by `buildReportHTML()`. The layout CSS is in `REPORT_CSS`.

The RedLens2 logo (a large embedded base64 image) was replaced by a text brand so the file stays small. Add your own logo in `.rh` if you want one.

The RedLens2 `backend/.env` was not copied, and neither were `__pycache__` folders. Do not share a `.env` file. Copy `backend/.env.example` to `backend/.env` and add your own key.
