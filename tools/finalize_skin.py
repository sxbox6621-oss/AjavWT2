"""Attach MOD and FX to a second press of MAIN and FILTER respectively.
TUI overlay data deliberately has duplicate version keys; preserve raw JSON.
"""
import re,json,pathlib,sys
P=pathlib.Path(__file__).resolve().parents[1]/"plugins"/"AjavWT2"
SK=P/"build"/"Ajav - VST - AjavWT2"/"Plugin Skins"
# Six hardware keys: MAIN/MOD, A, B, C, FILTER/FX, ENV.
src=SK/"TUI.json"
s=src.read_text()
for original,new,name in [(6,0,"MOD"),(7,4,"FX/PLAY")]:
    old=rf'("tabName": "{re.escape(name)}",\s*"fnKeyIndex": ){original}(,\s*"fnKeySubIndex": )0'
    s,n=re.subn(old,lambda m:f'{m[1]}{new}{m[2]}1',s)
    if n!=1:raise RuntimeError(f"Expected one unmodified {name} tab, found {n}")
src.write_text(s)
q=SK/"Q-Links.json";d=json.loads(q.read_text())
for x in d["Screen Mode Q-Links"]["map"]:
    if x["Tab"] in (7,8):
        x["Tab"]=1 if x["Tab"]==7 else 5
        x["SubTab"]=2
d["Screen Mode Q-Links"]["map"].sort(key=lambda x:(x["Tab"],x["SubTab"]))
q.write_text(json.dumps(d,indent=4)+"\n")
print("Eight views mapped to six function keys: MAIN/MOD, A, B, C, FILTER/FX, ENV.")
