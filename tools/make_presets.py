"""Deterministic original patches: 40 hand-designed sound recipes x 32 purposeful variations."""
from pathlib import Path
import json, hashlib, math
ROOT=Path(__file__).resolve().parents[1]/"plugins"/"AjavWT2"
# folder, name, wave A/B, position, cutoff, attack, decay, sustain, release, B level, B semi, B oct, voices, sub, drive
recipes=[
("Keys","Sunday Glass","Glass Reed","Air Keys",28,5800,3,1400,38,360,39,0,0,10,0,4),
("Keys","Porch Piano","Hammer EP","Warm Saw",31,6800,1,1150,27,190,13,0,0,10,0,6),
("Keys","Velvet Tines","Hammer EP","Velvet FM",55,6400,2,1800,39,360,44,0,1,10,0,4),
("Keys","Church Drawbar","Soft Organ","Harmonic Fifth",60,7600,12,800,83,210,32,0,0,12,0,8),
("Keys","Midnight EP","Air Keys","Hammer EP",28,2600,4,1600,42,360,54,0,0,10,0,3),
("Keys","Ivory Drip","Hollow Tri","Metal Bell",23,9000,1,1100,25,250,25,0,1,10,0,1),
("Bells","Atlanta Crystal","Metal Bell","Icy Chime",72,10500,1,1600,10,700,45,0,1,10,0,1),
("Bells","Ice Pendant","Icy Chime","Pure Motion",84,12800,1,2250,7,980,25,0,1,10,0,2),
("Bells","Chapel Chime","Metal Bell","Harmonic Fifth",42,7600,2,2600,14,900,31,7,1,10,0,2),
("Bells","Rain Droplet","Crystal Sweep","Air Keys",55,8800,1,630,4,520,32,0,1,10,0,2),
("Mallets","Bamboo Bounce","Marimba","Pure Motion",42,7000,1,470,5,160,25,0,1,10,0,3),
("Mallets","Wooden Block","Marimba","Hollow Tri",24,3400,1,220,0,120,27,0,1,10,0,2),
("Mallets","Golden Kalimba","Resonant Pluck","Icy Chime",36,6900,1,820,8,290,25,0,1,10,0,2),
("Plucks","Guitar Smoke","Harp Wire","Resonant Pluck",60,6100,2,710,18,310,38,0,0,10,0,7),
("Plucks","Street Nylon","Harp Wire","Hollow Tri",31,3800,1,830,12,260,22,0,0,10,0,4),
("Plucks","Frost Arp","Pulse Shift","Crystal Sweep",48,11300,1,340,3,210,22,12,0,10,0,4),
("Plucks","Dark Pizzicato","Resonant Pluck","String Bow",18,3300,2,430,4,150,33,0,0,10,0,5),
("Brass","Memphis Stab","Bright Brass","Brass Stack",68,4300,8,400,64,180,43,0,0,8,0,20),
("Brass","Street Fanfare","Brass Stack","Pulse Shift",46,6300,10,670,74,220,38,7,0,8,0,14),
("Brass","Victory Horn","Bright Brass","Harmonic Fifth",54,5100,18,730,82,340,29,0,0,8,0,14),
("Strings","Velvet Ensemble","String Bow","Silk Pad",38,4200,125,920,72,630,42,0,0,12,0,2),
("Strings","Night Violin","String Bow","Glass Reed",55,5800,45,800,82,390,32,0,1,10,0,3),
("Strings","Cinematic Low","String Bow","Warm Saw",20,2500,190,900,76,880,30,0,-1,10,0,7),
("Choir","Chapel Voices","Choir Aah","Formant Vowel",36,4700,160,1500,78,690,45,0,0,12,0,2),
("Choir","Ghost Choir","Formant Vowel","Silk Pad",62,3300,240,1700,74,1000,48,0,0,10,0,3),
("Winds","Air Flute","Flute Air","Pure Motion",24,8900,15,830,80,310,20,0,1,8,0,1),
("Winds","Midnight Reed","Glass Reed","Flute Air",18,3600,8,700,79,270,32,0,0,8,0,4),
("Leads","Southern Glide","Warm Saw","Pulse Shift",53,5500,4,380,82,160,44,0,0,1,0,20),
("Leads","Electric Whistle","Flute Air","Velvet FM",66,10800,4,260,78,230,38,0,1,1,0,3),
("Leads","Digital Siren","Digital Glass","Pulse Shift",55,6500,2,640,82,250,35,0,0,1,0,16),
("Leads","Neon Fifth","Harmonic Fifth","Warm Saw",44,7500,5,480,78,280,32,7,0,4,0,11),
("Pads","Smoke Horizon","Silk Pad","Vapor",66,4600,450,2100,72,1700,48,0,0,10,0,3),
("Pads","Late Night Fog","Vapor","Choir Aah",33,2600,760,3300,71,2200,39,0,0,10,0,2),
("Pads","Orbit Glass","Crystal Sweep","Silk Pad",81,9300,240,2750,76,1550,49,0,1,10,0,3),
("808","Sub Foundation","808 Core","Pure Motion",8,1800,1,2400,22,170,0,0,0,1,0,7),
("808","Knock City","808 Core","Rubber Bass",33,3200,1,1700,15,140,15,0,0,1,0,28),
("808","Glide Pressure","808 Core","Pure Motion",24,2600,1,3000,32,190,12,0,0,1,0,15),
("Bass","Rubber Bounce","Rubber Bass","Pulse Shift",48,1300,2,620,57,140,24,0,0,1,25,16),
("Bass","Reese Tunnel","Reese","Warm Saw",62,1700,8,980,81,210,43,0,0,1,32,21),
("Bass","Acid Alley","Acid Fold","Pulse Shift",69,880,2,410,51,130,21,0,0,1,27,24),
]
# 8 distinct production-ready voicings x 4 tone/space treatments, not random variants.
voicings=[
 ("Original",0,1.0,1.0,0,0,1,0),
 ("Wide",4,.97,1.12,6,16,3,0),
 ("Soft", -14,.63,1.2,-9,7,1,0),
 ("Bright",18,1.5,.82,10,4,1,0),
 ("Short",3,1.13,.52,-14,0,1,0),
 ("Long", -5,.85,1.75,8,12,1,0),
 ("Layered",9,1.05,1.05,15,8,2,1),
 ("Motion", -10,.95,1.16,3,12,2,-1),
]
colors=[
 ("Dry",.80,.80,0,0,0,0),
 ("Room",1.00,1.00,12,7,9,0),
 ("Haze",.84,1.35,29,14,18,3),
 ("Edge",1.25,.85,4,2,5,14),
]
pv=[]
def clip(v,a,b): return round(max(a,min(b,v)),3)
for category,name,w1,w2,pos,cut,atk,dec,sus,rel,b,semi,octave,poly,sub,drive in recipes:
 for vn,dp,cf,tm,dl,det,uni,layer in voicings:
  for cn,brightness,tail,rv,echo,ch,grit in colors:
   bass=category in ("808","Bass");is808=category=="808"
   # Adapt the same mix/profile concepts to mono sub so it never loses low-frequency weight.
   unison=1 if is808 else uni
   values={"volume":-7 if bass else -9,"poly":poly,
    "glide":(82 if "Glide" in name else 45) if poly==1 else 0,
    "atable":w1,"apos":clip(pos+dp,0,100),"alevel":88 if is808 else 78,
    "auni":unison,"adet":clip(7+det,0,60),"btable":w2,
    "bpos":clip(pos*.73+dp,0,100),"blevel":clip(b+dl if b else max(0,dl/2),0,68 if not is808 else 24),
    "bsemi":semi,"boct":octave,"buni":1 if bass else unison,
    "bdet":clip(9+det,0,60),"bpan":0 if bass else 11,
    "ctable":"Air Keys" if category in ("Keys","Mallets","Bells") else "Silk Pad",
    "clevel":0 if bass else (19 if layer==1 else 8 if layer==-1 else 0),"coct":1 if category in ("Keys","Bells","Plucks") else 0,
    "cpos":clip(30+dp,0,100),"cuni":1,
    "sub":sub,"noise":2 if category=="Winds" else 0,
    "cut":clip(cut*cf*brightness,20,18000),"res":20 if name=="Acid Alley" else 9 if bass else 14,
    "drive":clip(drive+grit,0,100),"fenv":12 if category in ("Pads","Strings","Choir") else 38 if category in ("Plucks","Brass","Bass","Mallets") else 7,
    "attack":clip(atk*tm,.5,4000),"decay":clip(dec*tm,4,8000),
    "sustain":clip(sus+dl/3,0,100),"release":clip(rel*tm*tail,4,8000),
    "fattack":clip(atk*.65,.5,4000),"fdecay":clip(dec*.60,4,8000),"fsustain":clip(sus*.5,0,100),"frelease":clip(rel,4,8000),
    "lrate":.7 if vn=="Motion" else 1.3,"ldepth":23 if vn=="Motion" and not bass else (6 if category in ("Pads","Strings","Choir") else 0),
    "ltarget":"A Position","l2rate":.28,"l2depth":14 if vn=="Motion" and not bass else 0,"l2target":"Cutoff",
    "verb":(0 if bass else rv),"delaymix":0 if bass else echo,"delaytime":280 if cn!="Haze" else 480,
    "feedback":22 if cn!="Haze" else 39,"chorus":0 if bass else ch,"width":0 if is808 else (140 if vn=="Wide" else 100),
    "dist":clip(grit+(drive*.24 if bass else 0),0,100),"comp":12 if bass else 0,
    "pitchdrop":(9 if name=="Knock City" else 3) if is808 else 0,"droptime":21 if is808 else 20,
   }
   if is808: values.update(aoct=0,boct=0,bsemi=0,filter="Low Pass",res=5,sub=0,fenv=0,attack=1)
   title=f"{name} {vn} {cn}"
   pv.append(dict(number=len(pv),group="Southern Signal",folder=category,name=title,values=values))
assert len(pv)==1280
assert len({json.dumps(p["values"],sort_keys=True) for p in pv})==1280
path=ROOT/"presets"/"presets.json"
path.parent.mkdir(parents=True,exist_ok=True)
path.write_text(json.dumps({"presets":pv},separators=(",",":"))+"\n")
print("Wrote",len(pv),"unique parameter sets;",path.stat().st_size,"bytes")
