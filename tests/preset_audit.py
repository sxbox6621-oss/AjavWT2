"""Convert the MPC library into a plain numeric fixture, run the native DSP audit."""
from pathlib import Path
import json, subprocess, sys
R=Path(__file__).resolve().parents[1];P=R/"plugins"/"AjavWT2";B=P/"build"
meta=json.loads(subprocess.check_output([str(R/"sdk/.sdk-tools/host_sim"),str(B/"native/ajavwt2.so"),"describe"],text=True))["params"][:77]
presets=json.loads((P/"presets/presets.json").read_text())["presets"]
with (B/"audit-input.txt").open("w") as f:
    for x in presets:
        vs=[]
        for p in meta:
            v=x["values"].get(p["id"],p["default"])
            if isinstance(v,str):v=p["choices"].index(v)
            if isinstance(v,bool):v=int(v)
            assert p["min"]<=v<=p["max"],(x["name"],p["id"],v)
            vs.append(str(v))
        f.write(str(x["number"])+" "+("1" if x["folder"] in ("808","Bass") else "0")+" "+" ".join(vs)+"\n")
subprocess.run(["g++","-std=c++17","-O2",str(R/"tests/preset_audit.cpp"),"-o",str(B/"preset_audit")],check=True)
with (B/"audit-input.txt").open() as f:
    subprocess.run([str(B/"preset_audit"),str(B/"audio-demos")],stdin=f,check=True)
