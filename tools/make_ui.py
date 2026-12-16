"""Draw touch-screen assets from the same native wavetable samples used by DSP.
No copied artwork. Requires Python Pillow; run after tools/wave_export.
"""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import subprocess, math, json, os
R=Path(__file__).resolve().parents[1]
P=R/"plugins"/"AjavWT2"; A=P/"assets"; A.mkdir(exist_ok=True)
SDK=R/"sdk"
FONT=SDK/"tools/fonts/TitilliumWeb-SemiBold.ttf"
BOLD=SDK/"tools/fonts/TitilliumWeb-Bold.ttf"
if not FONT.exists(): FONT="/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";BOLD=FONT
def font(s,b=False):return ImageFont.truetype(str(BOLD if b else FONT),s)
def txt(d,xy,t,size=22,col="#c4d3dc",b=False,anchor=None): d.text(xy,t,font=font(size,b),fill=col,anchor=anchor)
C="#54d5e4"; OR="#f2b46d"; BG="#141f28"; LINE="#3a5261"; ink="#edf8f9"
names=["Pure Motion","Warm Saw","Pulse Shift","Glass Reed","Hollow Tri","Velvet FM","Metal Bell","Bright Brass","Air Keys","Hammer EP","Marimba","Soft Organ","String Bow","Choir Aah","Formant Vowel","Flute Air","Harp Wire","Resonant Pluck","Dark Grit","Acid Fold","Silk Pad","Digital Glass","Vapor","Harmonic Fifth","Octave Split","Brass Stack","Reese","Rubber Bass","808 Core","Broken Pulse","Icy Chime","Crystal Sweep"]
def wave_samples():
    exe=R/"wave_export"
    subprocess.run(["g++","-std=c++17","-O2",str(R/"tools/wave_export.cpp"),"-o",str(exe)],check=True)
    s=subprocess.check_output([str(exe)],text=True)
    return [[list(map(float,line.split())) for line in s.splitlines()[w*16:(w+1)*16]] for w in range(32)]
waves=wave_samples()
def wave_frame(w,idx):
    # Wavetable waterfall: every line uses a real oscillator table frame.
    W,H=278,258; im=Image.new("RGB",(W*2,H*2),"#09141b");d=ImageDraw.Draw(im)
    def ln(points,col,wd=1):d.line([(round(x*2),round(y*2)) for x,y in points],fill=col,width=max(1,round(wd*2)))
    d.rounded_rectangle((1,1,W*2-2,H*2-2),radius=18,outline="#426570",width=2)
    for y in range(38,228,24):ln([(12,y),(W-12,y)],"#193441")
    for x in range(20,265,30):ln([(x,33),(x,224)],"#17303b")
    # perspective and selected morph frame
    for f in range(15,-1,-1):
       frame=waves[w][f]; z=f/15; y0=144-z*79; x0=13+z*41; ww=218-z*14
       points=[(x0+ww*i/127,y0-31*frame[i*2]) for i in range(128)]
       if f==idx: ln(points,"#65e5f0",2.2)
       else: ln(points,"#2b6979" if f%2==0 else "#22505d",.8)
    vals=waves[w][idx];pts=[(12+254*i/255,197-26*max(-1.5,min(1.5,v))) for i,v in enumerate(vals)]
    ln([(12,197),(266,197)],"#344f5c")
    ln(pts,OR,1.6)
    d.line((22,451,534,451),fill="#29434d",width=2)
    d.line((24,464,532,464),fill="#344957",width=4)
    d.line((24,464,int(24+508*idx/15),464),fill="#54d5e4",width=4)
    txt(d,(24,8),names[w],34,ink,True)
    txt(d,(24,474),f"FRAME {idx+1:02d}/16",25,"#87b9c8",True)
    return im.resize((W,H),Image.Resampling.LANCZOS)
for w in range(32):
    strip=Image.new("RGB",(278,258*8))
    for j in range(8):strip.paste(wave_frame(w,round(j*15/7)),(0,j*258))
    strip.save(A/f"wt_{w:02}.png",optimize=True)
def lineart(kind,i,mode=0):
    W,H=278,258; im=Image.new("RGB",(W,H),"#0b151b");d=ImageDraw.Draw(im)
    d.rounded_rectangle((0,0,W-1,H-1),radius=12,outline=LINE,width=2)
    for x in range(20,W-10,24): d.line((x,40,x,H-20),fill="#19323e")
    for y in range(42,H-20,24): d.line((15,y,W-15,y),fill="#19323e")
    points=[]
    if kind=="lfo":
      modes=["SINE","TRIANGLE","RAMP UP","SQUARE","RAMP DOWN"]
      for x in range(241):
       t=x/240
       f=[math.sin(2*math.pi*t),1-4*abs(t-.5),2*t-1,1 if t<.5 else -1,1-2*t][i]
       points.append((18+x,135-73*f))
      title=modes[i]
    elif kind=="amp":
      # Shows changing attack trajectory only, not other envelope parameters.
      t=.02+.7*i/7
      for x in range(241):
       f=x/240;v=min(1,f/t);points.append((18+x,219-158*v))
      title="ATTACK SLOPE"
    else:
      cutoff=20*(900**(i/11))
      for x in range(241):
       hz=20*(1000**(x/240)); t=hz/cutoff; den=math.sqrt((1-t*t)**2+2*t*t); mag=[1/den,t*t/den,t/den,abs(1-t*t)/den,1][mode]
       db=max(-48,20*math.log10(max(mag,1e-8)));points.append((18+x,50-db*3.4))
      title=["LOW PASS","HIGH PASS","BAND PASS","NOTCH","BYPASS"][mode]+" · RESPONSE"
    txt(d,(12,6),title,20,ink,True)
    d.line(points,fill=C,width=3)
    return im
for kind,frames in [("lfo",5),("amp",8)]:
    im=Image.new("RGB",(278,258*frames))
    for j in range(frames):im.paste(lineart(kind,j),(0,258*j))
    im.save(A/(kind+".png"),optimize=True)

for mode in range(5):
    im=Image.new("RGB",(278,258*12))
    for j in range(12):im.paste(lineart("filter",j,mode),(0,258*j))
    im.save(A/f"filter_{mode}.png",optimize=True)
# Original brushed-metal dial with precision tick marks and luminous arc.
# All 127 images share the same geometry, only the pointer and arc move.
S=180
base=Image.new("RGBA",(S,S),(0,0,0,0));px=base.load()
for y in range(S):
    for x in range(S):
        dx=x-(S-1)/2;dy=y-(S-1)/2; rad=math.hypot(dx,dy);th=math.atan2(dy,dx)
        if 49<=rad<=66:
            v=int(30+12*math.sin(th+1.4)+16*(66-rad)/17);px[x,y]=(v,v+5,v+9,255)
        elif rad<49:
            v=int(49+10*math.sin(th+1.1)+8*math.cos(2*th)+3*math.sin(rad*2))
            px[x,y]=(v,v+8,v+13,255)
kit=Image.new("RGBA",(90,90*127))
for frame in range(127):
    im=base.copy();d=ImageDraw.Draw(im)
    for j in range(19):
        th=math.radians(135+j*270/18)
        r1=75 if j%3==0 else 78;r2=83
        d.line((90+r1*math.cos(th),90+r1*math.sin(th),90+r2*math.cos(th),90+r2*math.sin(th)),fill="#607581",width=2)
    d.arc((19,19,161,161),135,405,fill="#38515d",width=7)
    d.arc((19,19,161,161),135,135+270*frame/126,fill="#54d5e4",width=7)
    th=math.radians(135+270*frame/126)
    d.line((90+32*math.cos(th),90+32*math.sin(th),90+53*math.cos(th),90+53*math.sin(th)),fill="#e9ffff",width=5)
    kit.paste(im.resize((90,90),Image.Resampling.LANCZOS),(0,frame*90))
kit.save(A/"precision_dial.png",optimize=True)
meter=Image.new("RGB",(142,13*32))
for j in range(32):
    d=ImageDraw.Draw(meter)
    for k in range(31):
        x=k*4.5; col=(("#54d5e4" if k<22 else "#f2b46d" if k<28 else "#f28c88") if k<j else "#304652")
        d.rounded_rectangle((int(x),13*j+2,int(x+3),13*j+11),radius=1,fill=col)
meter.save(A/"peak_strip.png",optimize=True)

# Touch page layout: one identity, 4 columns of hardware groups. Graphics behind controls.
def bg(name,groups,display_rects):
    im=Image.new("RGB",(1280,628));d=ImageDraw.Draw(im)
    for y in range(628):
      u=y/627;d.line((0,y,1279,y),fill=(int(25-12*u),int(39-18*u),int(48-20*u)))
    for x,y,w,h in display_rects:
      d.rounded_rectangle((x-7,y-7,x+w+7,y+h+7),radius=13,fill="#0b141b",outline="#2f5968",width=2)
    for col,(title,top,bot) in enumerate(groups):
      if top is None:continue
      x=15+320*col;y=37+151*top;h=(bot-top)*151+125
      d.rounded_rectangle((x,y,x+294,y+h),radius=13,fill="#1b2b35",outline="#3b5361",width=2)
      d.line((x+12,y+3,x+282,y+3),fill="#547282",width=1)
      if top==0:txt(d,(x+5,3),title.upper(),25,C,True)
      else:txt(d,(x+5,y-27),title.upper(),21,C,True)
    if name=="main":
      txt(d,(1101,0),"L",15,ink,True);txt(d,(1101,15),"R",15,ink,True)
      for col in range(3):
        x=15+320*col;d.rounded_rectangle((x,489,x+294,615),radius=13,fill="#1b2b35",outline="#3b5361",width=2)
    d.line((0,627,1280,627),fill="#365b68",width=2)
    im.save(A/("page_"+name+".png"),optimize=True)
def ctl(name,widget="knob",menu=False):
    if not name:return "empty"
    x={"param":name,"widget":widget}
    if menu:x["overlay"]="menu"
    return x
def grid(cols):
    return [cols[c][r] if r<len(cols[c]) else "empty" for r in range(4) for c in range(4)]
def art_waves(letter,x,y,w=278,h=258):
    return [{"image":f"wt_{i:02}.png","x":x,"y":y,"w":w,"h":h,"frames":8,"param":f"{letter} Scan",
      "visibleWhen":{"param":f"{letter} Wave","choice":n}} for i,n in enumerate(names)]
pages=[]
# Performance dashboard has three data-bound waterfall plots, each using real waveform frames.
maincols=[]
for L in "ABC":maincols.append([ctl(L+" Position"),"empty","empty",ctl(L+" Wave",menu=True)])
maincols.append([ctl("Cutoff"),ctl("Tone"),ctl("Motion"),ctl("Master","fader")])
art=[]
for i,L in enumerate("ABC"):art+=art_waves(L,23+320*i,196)
art += [dict(image="peak_strip.png",x=1118,y=4+i*15,w=142,h=13,param="Peak "+ch,frames=32) for i,ch in enumerate("LR")]
bg("main",[("OSC A",0,0),("OSC B",0,0),("OSC C",0,0),("PERFORM",0,3)],[(23+320*i,196,278,258) for i in range(3)])
pages.append(dict(name="MAIN",background="page_main.png",controls=grid(maincols),art=art))
for L in "ABC":
    # left columns grouped by source and voicing; right monitor and warp.
    cols=[[ctl(L+" Wave",menu=True),ctl(L+" Position"),ctl(L+" Level","fader"),ctl(L+" Pan")],
      [ctl(L+" Octave"),ctl(L+" Semi"),ctl(L+" Unison"),ctl(L+" Detune")],
      ["empty","empty","empty",ctl(L+" Warp Mode",menu=True)],
      ["empty","empty","empty",ctl(L+" Warp")]]
    bg("osc"+L.lower(),[(f"OSC {L} SOURCE",0,3),("VOICING",0,3),("WARP MODE",3,3),("WARP DEPTH",3,3)],[(663,45,598,408)])
    pages.append(dict(name="OSC "+L,background="page_osc"+L.lower()+".png",controls=grid(cols),art=art_waves(L,663,45,598,408)))
cols=[[ctl("Cutoff"),ctl("Resonance"),ctl("Filter Type",menu=True),ctl("Filter Drive")],
 [ctl("Filter 2 Cut"),ctl("Filter 2 Res"),ctl("Filter 2 Type",menu=True),ctl("Filter 2 Mix","fader")],
 [ctl("Filter Env"),ctl("Key Track"),"empty","empty"],
 ["empty","empty","empty","empty"]]
bg("filter",[("FILTER 1",0,3),("FILTER 2",0,3),("MODULATION",0,1),("",None,None)],[(663,346,598,258)])
pages.append(dict(name="FILTER",background="page_filter.png",controls=grid(cols),art=[dict(image=f"filter_{i}.png",x=663,y=346,w=598,h=258,param="Cutoff",frames=12,visibleWhen={"param":"Filter Type","choice":n}) for i,n in enumerate(["Low Pass","High Pass","Band Pass","Notch","Bypass"])]))
cols=[[ctl("Amp Attack","fader"),ctl("Amp Decay","fader"),ctl("Amp Sustain","fader"),ctl("Amp Release","fader")],
 [ctl("Env Attack","fader"),ctl("Env Decay","fader"),ctl("Env Sustain","fader"),ctl("Env Release","fader")],
 [ctl("Pitch Drop"),ctl("Drop Time"),"empty","empty"],["empty","empty","empty","empty"]]
bg("env",[("AMPLITUDE",0,3),("FILTER ENV",0,3),("TRANSIENT",0,1),("",None,None)],[(663,346,598,258)])
pages.append(dict(name="ENV",background="page_env.png",controls=grid(cols),art=[dict(image="amp.png",x=663,y=346,w=598,h=258,param="Amp Attack",frames=8)]))
cols=[[ctl("LFO 1 Rate"),ctl("LFO 1 Shape",menu=True),ctl("LFO 1 Depth"),ctl("LFO 1 Target",menu=True)],
 [ctl("LFO 2 Rate"),ctl("LFO 2 Shape",menu=True),ctl("LFO 2 Depth"),ctl("LFO 2 Target",menu=True)],
 [ctl("Tempo Sync","switch"),"empty","empty","empty"],["empty","empty","empty","empty"]]
bg("mod",[("LFO 1",0,3),("LFO 2",0,3),("CLOCK",0,0),("",None,None)],[(663,196,278,258),(983,196,278,258)])
pages.append(dict(name="MOD",background="page_mod.png",controls=grid(cols),art=[dict(image="lfo.png",x=663+320*i,y=196,w=278,h=258,param=f"LFO {i+1} Shape",frames=5) for i in range(2)]))
cols=[[ctl("Chorus"),ctl("Echo Mix","fader"),ctl("Echo Time"),ctl("Feedback")],
 [ctl("Reverb"),ctl("Stereo Width"),ctl("Distortion"),ctl("Compression")],
 [ctl("Space"),ctl("Punch"),ctl("Sub Level","fader"),ctl("Noise","fader")],
 [ctl("Voices",menu=False),ctl("Glide"),ctl("Bend Range"),ctl("Master","fader")]]
bg("fx",[("STEREO ECHO",0,3),("SPACE & COLOR",0,3),("MACROS / MIX",0,3),("PERFORMANCE",0,3)],[])
pages.append(dict(name="FX/PLAY",background="page_fx.png",controls=grid(cols)))
ui={"kit":{"theme":"cyan","accent":"ff54d5e4"},"style":{"background":"ff141f28","accent":"ff54d5e4","text":"ffedf8f9","muted":"ffb9cdd7"},"qlinkGroups":"columns","knobImage":"precision_dial.png","knobFrames":127,"pages":pages}
(P/"ui.json").write_text(json.dumps(ui,indent=2)+"\n")
print("Generated",len(pages),"touch pages;",len(list(A.glob("*.png"))),"assets")
