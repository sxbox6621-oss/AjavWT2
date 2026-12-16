#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
P=plugins/AjavWT2
B="$P/build"
SDK=sdk
test -d "$SDK"
export ZIG="${ZIG:-$(python3 -c 'import pathlib, ziglang; print(pathlib.Path(ziglang.__file__).parent / "zig")')}"
python3 tools/make_presets.py
python3 tools/make_ui.py
python3 "$SDK/tools/build.py" "$P" --target all
python3 tools/finalize_skin.py
python3 "$SDK/tools/validate.py" "$P" --strict
"$SDK/.sdk-tools/host_sim" "$B/native/ajavwt2.so" test --seconds 2 --notes 60,63,67 --wav "$B/test.wav"
python3 tests/preset_audit.py
g++ -std=c++17 -O2 -I"$SDK/framework" tests/telemetry.cpp -o "$B/telemetry" -ldl
"$B/telemetry" "$B/native/ajavwt2.so"
python3 "$SDK/tools/preview_ui.py" "$P"
cp "$P/README.md" "$B/Ajav - VST - AjavWT2/README.md"
cp "$SDK/LICENSE" "$B/Ajav - VST - AjavWT2/THIRD_PARTY_LICENSES.txt"
mkdir -p dist
python3 "$SDK/tools/package.py" "$P" --out dist
python3 - <<'PY'
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import hashlib
with ZipFile("dist/ajavwt2-1.0.0-audio-demos.zip","w",ZIP_DEFLATED) as z:
    for p in sorted(Path("plugins/AjavWT2/build/audio-demos").glob("*.wav")):
        z.write(p,p.name)
for p in Path("dist").glob("*.zip"):
    with ZipFile(p) as z:
        assert z.testzip() is None
        if p.name.endswith("-mpc.zip"):
            assert sum(n.endswith(".xpl") for n in z.namelist())==1280
            assert sum(n.endswith(".so") for n in z.namelist())==2
Path("dist/SHA256SUMS").write_text("".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}\n" for p in sorted(Path("dist").glob("*.zip"))))
PY
