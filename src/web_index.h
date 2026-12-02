// สร้างอัตโนมัติจาก tools/embed_web.py — อย่าแก้ไฟล์นี้ตรง ๆ
#pragma once
#include <pgmspace.h>
static const char INDEX_HTML[] PROGMEM =
R"NUIHTML(<!doctype html>
<html lang="th">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="theme-color" content="#000000">
<title>Nui Racing</title>
<style>
/* ============================================================
   Nui Racing — Smart Gauge app  (สีตามภาพต้นแบบ)
   ออกแบบที่ความสูง 720 หน่วย แล้วย่อ/ขยายให้พอดีจอด้วย JS (--s)
   ============================================================ */
:root{
  --bg:#000; --ink:#fff; --dim:#9fb0c8; --dim2:#6b7c96;
  --blue:#0a66f0; --blue2:#1f86ff; --blue3:#0169ee; --edge:#0b3f9a; --edge2:#1b6fd8;
  --cyan:#37dbff; --cyan2:#0f9fe3; --green:#2cf53a; --green2:#36f902; --yel:#ffe500; --yel2:#ffd400;
  --org:#fb6737; --red:#ff0314; --red2:#ca0411; --purp:#d608f7; --purp2:#771ab5;
  --panel:#060a11; --panel2:#0b121c; --line:#1a2c47;
  --s:1;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0;height:100%;background:#000;overflow:hidden;overscroll-behavior:none;
  -webkit-user-select:none;user-select:none;-webkit-touch-callout:none;
  font-family:"Noto Sans Thai","Sarabun",system-ui,-apple-system,"Segoe UI",Roboto,"Helvetica Neue",Arial,sans-serif;color:var(--ink)}
button{font:inherit;color:inherit;background:none;border:0;padding:0;cursor:pointer}
svg{display:block}
#stage{position:fixed;left:0;top:0;width:100vw;height:100vh;height:100dvh;overflow:hidden;background:#000}
#app{position:absolute;left:0;top:0;transform-origin:0 0;height:720px;display:flex;flex-direction:column;gap:8px;
  padding:8px calc(12px + env(safe-area-inset-right) / var(--s)) 10px calc(12px + env(safe-area-inset-left) / var(--s));
  background:radial-gradient(900px 520px at 12% 40%,#031a45 0%,#020a1c 45%,#000 80%),#000}
.num{font-style:italic;font-weight:800;font-variant-numeric:tabular-nums;letter-spacing:.5px}

/* ---------- แถบบน ---------- */
#top{flex:0 0 60px;display:flex;align-items:center;gap:12px;padding:0 14px;border-radius:16px;
  background:linear-gradient(180deg,#0c1320,#05080e);border:1.5px solid var(--edge);box-shadow:0 0 14px #0a4ad055 inset,0 0 10px #0a3ea855}
#btnBack{width:44px;height:44px;display:none;align-items:center;justify-content:center;color:#fff}
#btnBack svg{width:34px;height:34px}
.logo{height:42px;width:auto;flex:0 0 auto}
.ttl{font-size:25px;font-weight:700;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;display:none}
.ttl::before{content:"|";margin:0 10px 0 2px;font-weight:400;color:#fff}
.topR{margin-left:auto;display:none;align-items:center;gap:16px;white-space:nowrap}
body[data-page="home"] #topR-home,body[data-page="afmap"] #topR-af,body[data-page="drive"] #topR-drive{display:flex}
body:not([data-page="home"]) #btnBack,body[data-page="afmap"] #btnBack{display:flex}
body[data-page="home"] #btnBack{display:none}
body:not([data-page="home"]) .ttl{display:block}
.sep{width:2px;height:30px;background:#fff;opacity:.85}
#ecuDot{width:16px;height:16px;border-radius:50%;background:#36f902;box-shadow:0 0 10px #36f902}
#ecuTxt{font-size:21px;font-weight:600;color:#2cf53a}
#topR-home .ico{width:30px;height:30px}
.ic-bt{color:#0a8cff}.ic-gps{color:#0a8cff}
.off{color:#5c6b82!important}
#clock{font-size:24px;font-weight:600}
.gearBtn{width:40px;height:40px;color:#c2cbd9}.gearBtn svg{width:40px;height:40px}
.kline{display:flex;align-items:center;gap:8px;font-size:20px;font-weight:600;color:#e8eefc}
.kline svg{width:28px;height:28px;color:#aab6c9}
.afhead{font-size:25px;font-weight:700}
.afhead b{font-style:italic}
.afhead .y{color:var(--yel)}
.afhead .g{background:linear-gradient(90deg,#ffe500,#5df000);-webkit-background-clip:text;background-clip:text;color:transparent}
.recPill{display:flex;align-items:center;gap:12px;height:46px;padding:0 24px;border-radius:14px;background:#04070d;border:2px solid #cfd8ea;font-size:26px;font-weight:700}
.recPill i{width:24px;height:24px;border-radius:50%;background:#ff1a1a;box-shadow:0 0 12px #ff1a1a}
.recPill.on i{animation:blink 1s steps(2) infinite}
.recPill.idle i{background:#7a1a1a;box-shadow:none}
.stopBtn{height:46px;padding:0 28px;border-radius:14px;background:linear-gradient(180deg,#14337f,#0b1f55);border:2px solid #2f6fe0;font-size:24px;font-weight:700}
@keyframes blink{50%{opacity:.25}}

/* ---------- เนื้อหา / หน้า ---------- */
#views{flex:1;min-height:0;position:relative}
.view{position:absolute;inset:0;display:none}
.view.on{display:block}

/* ---------- แถบเมนูล่าง ---------- */
#nav{flex:0 0 82px;display:flex;gap:2px;padding:6px;border-radius:18px;background:linear-gradient(180deg,#101a28,#080e17);border:1.5px solid #0b3f9a}
.nb{flex:1;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:2px;border-radius:14px;color:#d4dcea;font-size:19px;font-weight:600;position:relative}
.nb svg{width:36px;height:36px}
.nb.on{background:linear-gradient(180deg,#0f7bff,#0a58d8);color:#fff;box-shadow:0 0 18px #0a66f099,0 0 0 1px #6aa8ff88 inset}
.nb[data-go="dtc"] svg{color:#ff3b30}
.nb[data-go="dtc"].on svg{color:#ff3b30;filter:drop-shadow(0 0 4px #fff6)}
.nb .badge{position:absolute;right:26%;top:4px;min-width:22px;height:22px;border-radius:11px;background:#ff1a1a;color:#fff;font-size:14px;line-height:22px;text-align:center;display:none;font-weight:800;padding:0 5px}

/* ---------- ช่องแจ้งเตือน/ข้อความ ---------- */
#alertbar{position:absolute;left:50%;top:76px;transform:translateX(-50%);z-index:30;display:none;gap:10px;flex-direction:column;align-items:center;pointer-events:none}
.alertchip{padding:8px 26px;border-radius:12px;font-size:28px;font-weight:800;color:#fff;background:#c40a1c;border:2px solid #ff6a74;box-shadow:0 0 22px #ff0314aa;animation:pulse .7s infinite alternate}
.alertchip.y{background:#a97a00;border-color:#ffd400;box-shadow:0 0 22px #ffd40099}
.alertchip.p{background:#6a14a8;border-color:#d608f7;box-shadow:0 0 22px #d608f799}
@keyframes pulse{to{transform:scale(1.04);filter:brightness(1.3)}}
#banner{position:absolute;left:50%;bottom:104px;transform:translateX(-50%);z-index:25;display:none;align-items:center;gap:14px;padding:10px 18px;border-radius:14px;background:#0b1424ee;border:1.5px solid #2f6fe0;font-size:19px;max-width:92%;text-align:center}
#banner.show{display:flex}
#banner button{padding:7px 16px;border-radius:10px;background:#0a66f0;font-weight:700}
#toast{position:absolute;left:50%;bottom:110px;transform:translateX(-50%);z-index:40;padding:12px 26px;border-radius:14px;background:#0d1a30f2;border:1.5px solid #2f6fe0;font-size:21px;font-weight:600;opacity:0;pointer-events:none;transition:opacity .25s}
#toast.show{opacity:1}
#modal{position:absolute;inset:0;z-index:50;background:#000b;display:none;align-items:center;justify-content:center}
#modal.show{display:flex}
#modal .box{width:520px;max-width:90%;padding:26px;border-radius:20px;background:#08101c;border:2px solid #2f6fe0;text-align:center}
#modal .msg{font-size:25px;font-weight:600;line-height:1.4;margin-bottom:22px}
#modal .btns{display:flex;gap:16px;justify-content:center}
.btn{min-height:48px;padding:0 26px;border-radius:14px;background:linear-gradient(180deg,#14337f,#0b1f55);border:2px solid #2f6fe0;font-size:21px;font-weight:700;display:inline-flex;align-items:center;justify-content:center;gap:10px}
.btn.red{background:linear-gradient(180deg,#a80c1d,#6a0612);border-color:#ff4a58}
.btn.grn{background:linear-gradient(180deg,#0e7a2a,#07491a);border-color:#2cf53a}
.btn.ghost{background:#0a1018;border-color:#2a3d5c;color:#cfd8ea}
.btn.sm{min-height:40px;padding:0 16px;font-size:18px;border-radius:12px}
.btn svg{width:26px;height:26px}
.btn.dis{opacity:.45;pointer-events:none}

/* ============================================================
   HOME
   ============================================================ */
.home{position:absolute;inset:0;display:grid;grid-template-columns:repeat(24,1fr);grid-template-rows:repe)NUIHTML"
R"NUIHTML(at(20,1fr);gap:8px 8px}
.tile{position:relative;--c:#37dbff;--c2:#0b3560;--cut:18px;--poly:polygon(var(--cut) 0,calc(100% - var(--cut)) 0,100% var(--cut),100% calc(100% - var(--cut)),calc(100% - var(--cut)) 100%,var(--cut) 100%,0 calc(100% - var(--cut)),0 var(--cut));
  display:flex;flex-direction:column;justify-content:center;padding:6px 16px;min-width:0}
.tile::before,.tile::after{content:"";position:absolute;pointer-events:none;clip-path:var(--poly)}
.tile::before{inset:0;background:linear-gradient(135deg,var(--c),var(--c2) 60%,var(--c))}
.tile::after{inset:2.5px;background:radial-gradient(120% 140% at 30% 0%,#101a2a 0%,#070b12 55%,#030509 100%)}
.tile>*{position:relative;z-index:1}
.tl{display:flex;align-items:center;gap:10px;font-size:23px;font-weight:600;color:#fff;white-space:nowrap}
.tl svg{width:34px;height:34px;flex:0 0 auto}
.tv{display:flex;align-items:baseline;justify-content:center;gap:8px;line-height:1;margin-top:2px}
.tv .num{font-size:54px}
.tv small{font-size:20px;color:#b8c4d8;font-weight:600;font-style:italic}
.c-green{color:var(--green)}.c-yel{color:var(--yel)}.c-cyan{color:#39cdfc}.c-red{color:#ff2a3a}.c-org{color:#ff9a1f}.c-purp{color:var(--purp)}.c-w{color:#fff}.c-dim{color:#6b7c96}
.t-dial{grid-area:1/1/15/11;position:relative}
.t-gps{grid-area:2/12/9/19;--c:#37dbff;--c2:#0b3a6a;--poly:polygon(5% 0,94% 0,100% 12%,100% 88%,94% 100%,5% 100%,0 80%,0 20%);padding:8px 24px}
.t-gps .tl{font-size:28px}
.t-gps .tl svg{width:46px;height:46px;color:#37b8ff}
.t-gps .tv{margin-top:6px}.t-gps .tv .num{font-size:104px}.t-gps .tv small{font-size:28px;align-self:flex-end;margin-bottom:12px;font-style:normal}
.t-af{grid-area:2/19/6/25;--c:#2fb8f0;--c2:#124a78}
.t-tps{grid-area:6/19/11/25;--c:#ffbf00;--c2:#5a4300}
.t-map{grid-area:11/9/16/14;--c:#37dbff;--c2:#0b3a6a}
.t-eot{grid-area:11/14/16/19;--c:#8a1fd0;--c2:#2d0a52}
.t-heat{grid-area:11/19/16/25;--c:#f90419;--c2:#5a0610}
.t-lt{grid-area:16/1/21/6;--c:#36f902;--c2:#0e4a08}
.t-st{grid-area:16/6/21/10;--c:#39cdfc;--c2:#0b3a6a}
.t-spk{grid-area:16/10/21/15;--c:#ffdd01;--c2:#5a4d00}
.t-inj{grid-area:16/15/21/20;--c:#fb6737;--c2:#5a2210}
.t-mode{grid-area:16/20/21/25;--c:#771ab5;--c2:#2a0a48}
.tile.flash::before{animation:edgeflash .6s infinite alternate}
@keyframes edgeflash{to{filter:brightness(2.2) saturate(1.4)}}
.t-dial svg{position:absolute;left:0;top:0;width:100%;height:100%}
.t-dial .ctr{position:absolute;left:0;right:0;top:51%;display:flex;flex-direction:column;align-items:center;transform:translateY(-8%);pointer-events:none}
.t-dial .rpmv{font-size:60px;line-height:1;text-shadow:0 0 18px #0008}
.t-dial .rpml{font-size:32px;font-weight:800;font-style:italic;color:var(--red);line-height:1;margin-top:4px}
.wot{margin-top:8px;padding:3px 26px 3px 22px;background:linear-gradient(180deg,#e0061c,#a30010);transform:skewX(-18deg);border:1px solid #ff6a74;font-size:27px;font-weight:800;font-style:italic;letter-spacing:1px;visibility:hidden}
.wot span{display:inline-block;transform:skewX(18deg)}
.wot.on{visibility:visible}

/* ============================================================
   AF MAP
   ============================================================ */
.split{position:absolute;inset:0;display:flex;gap:8px}
.side{flex:0 0 150px;display:flex;flex-direction:column;gap:2px;padding:8px 6px;border-radius:16px;background:linear-gradient(180deg,#0a111c,#04070c);border:1.5px solid #123a80;overflow:auto}
.sb{min-height:62px;padding:0 12px;border-radius:12px;display:flex;align-items:center;font-size:21px;font-weight:700;text-align:left;color:#e8eefc;line-height:1.15}
.sb.on{background:linear-gradient(180deg,#2f8dff,#0a63f5);color:#fff;box-shadow:0 0 14px #0a66f088}
.side .sp{flex:1}
.side .mini{display:flex;flex-direction:column;gap:6px;padding:4px 2px}
.chips{display:flex;gap:4px}
.chip{flex:1;height:36px;border-radius:9px;background:#0a1220;border:1.5px solid #213a63;font-size:16px;font-weight:700;color:#cfd8ea}
.chip.on{background:#0a63f5;border-color:#6aa8ff;color:#fff}
.main{flex:1;min-width:0;position:relative;display:flex;flex-direction:column}
.afwrap{flex:1;min-height:0;display:grid;border-radius:14px;overflow:auto;-webkit-overflow-scrolling:touch;align-content:start;border:1.5px solid #1d2f4d;background:#04070c;gap:0}
.afc{position:relative;display:flex;align-items:center;justify-content:center;border:1px solid #0b1626;font-weight:800;font-size:24px;color:#0a0a0a;
  background:var(--cc);background-image:linear-gradient(180deg,#fff3,#0003)}
.afc.empty{background:#0a1018;color:#33425a;font-weight:600;background-image:none}
.afc.cur{outline:3px solid #fff;outline-offset:-3px;z-index:2;box-shadow:0 0 16px #fff8;animation:curpulse 1s infinite alternate}
@keyframes curpulse{to{outline-color:#000}}
.afh{display:flex;align-items:center;justify-content:center;background:linear-gradient(180deg,#0c1320,#05080d);border:1px solid #1d2f4d;color:#fff;font-weight:700;font-size:23px}
.afh{position:sticky;top:0;z-index:3}.afh.rr{top:auto;left:0;z-index:2;background:#070b12}.afh.corner{position:sticky;top:0;left:0;z-index:5;font-size:17px}
.afh.corner::before{content:"";position:absolute;inset:0;background:linear-gradient(to top right,transparent calc(50% - 1px),#c9d3e6 50%,transparent calc(50% + 1px))}
.afh.corner span{position:absolute;font-size:17px}
.afh.corner .a{right:8px;top:6px}.afh.corner .b{left:8px;bottom:6px}
.afh.rr{justify-content:flex-start;padding-left:18px;font-size:23px}
.chartBox{flex:1;min-height:0;position:relative;border-radius:14px;border:1.5px solid #1d2f4d;background:#04070c;overflow:hidden}
.chartBox canvas{position:absolute;inset:0;width:100%;height:100%}
.pickrow{display:flex;gap:6px;padding:6px 8px;flex-wrap:nowrap;overflow-x:auto;position:absolute;left:0;right:0;top:0;z-index:3}
.pickrow .chip{flex:0 0 auto;min-width:72px;padding:0 10px}
.afnote{font-size:16px;color:#9fb0c8;margin-top:6px;display:flex;gap:16px;align-items:center;flex-wrap:wrap}
.legend{display:flex;gap:18px;align-items:center}
.legend i{display:inline-block;width:20px;height:6px;border-radius:3px;margin-right:6px;vertical-align:middle}

/* ============================================================
   DTC
   ============================================================ */
.dtcmain{flex:1;min-width:0;display:flex;flex-direction:column;gap:8px;min-height:0}
.box{border-radius:14px;background:linear-gradient(180deg,#0a111c,#05080e);border:1.5px solid #1b3a6e;padding:12px 18px}
.dtctop{display:flex;align-items:center;gap:16px}
.dtcalert{display:flex;align-items:center;gap:12px;font-size:28px;font-weight:700;color:#ff2a2a}
.dtcalert svg{width:38px;height:38px}
.dtcalert.ok{color:#32e24b}
.dtcbtns{margin-left:auto;display:flex;gap:10px}
.dtclist{margin-top:6px;max-height:210px;overflow:auto}
.dtcrow{display:flex;align-items:center;gap:22px;padding:8px 0}
.dtcrow+.dtcrow{border-top:1px solid #16263f}
.dtccode{font-size:56px;color:var(--yel2);min-width:190px}
.dtcvl{width:2px;align-self:stretch;background:#fff4}
.dtcdesc{font-size:25px;font-weight:600;line-height:1.25}
.dtcdesc small{display:block;font-size:18px;color:#9fb0c8;font-weight:500}
.rt{flex:1;min-height:0;display:flex;flex-direction:column}
.rt h4{margin:0 0 8px;font-size:25px;font-weight:700;display:flex;align-items:center;gap:10px}
.rt h4 svg{width:32px;height:32px;color:#32e24b}
.rtgrid{flex:1;display:grid;grid-template-columns:1fr 1fr;gap:10px;min-height:0}
.rtcard{border-radius:12px;border:1.5px solid #1b3a6e;background:#050a12;padding:10px 18px;display:flex;flex-direction:column;justify-content:space-around}
.rtrow{display:flex;align-items:baseline;justify-content:space-between;font-size:25px;font-weight:600}
.rtrow .num{font-size:35px;color:var(--green)}
.rtrow small{font-size:22px;color:#cfe;font-style:italic;margin-left:6px;font-weight:700}
.rtrow .num.bad{color:#ff3b3b}.rtrow .num.warn{color:#ffd400}.rtrow .num.dim{color:#5c6b82}

/* ---------- Sensors ---------- */
.sgrid{position:absolute;inset:0;overflow:auto;display:grid;grid-template-colum)NUIHTML"
R"NUIHTML(ns:repeat(4,1fr);grid-auto-rows:minmax(120px,auto);gap:10px;align-content:start;padding-bottom:4px}
.scard{border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:10px 14px;display:flex;flex-direction:column;justify-content:space-between;position:relative;overflow:hidden}
.scard .k{font-size:20px;color:#b8c4d8;font-weight:600}
.scard .v{font-size:44px;line-height:1.1}
.scard .v small{font-size:19px;color:#b8c4d8;margin-left:6px;font-style:italic}
.scard .bar{height:7px;border-radius:4px;background:#122035;overflow:hidden}
.scard .bar i{display:block;height:100%;width:0;background:var(--green);transition:width .15s}
.shead{grid-column:1/-1;font-size:22px;font-weight:700;color:#8fb6ff;padding:4px 4px 0}
.sinfo{grid-column:1/-1}

/* ============================================================
   DRIVE (ไล่รถ)
   ============================================================ */
.tabs{display:flex;gap:10px;margin-bottom:8px}
.tabb{height:50px;padding:0 24px;border-radius:12px;font-size:24px;font-weight:700;background:#0a1220;border:1.5px solid #1d2f4d;color:#e8eefc}
.tabb.on{background:linear-gradient(180deg,#2f8dff,#0a63f5);border-color:#6aa8ff;color:#fff;box-shadow:0 0 12px #0a66f088}
.drv{position:absolute;inset:0;display:flex;flex-direction:column}
.drvbody{flex:1;min-height:0;display:none}
.drvbody.on{display:flex;gap:8px}
.stats{flex:0 0 220px;display:flex;flex-direction:column;gap:0;border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);overflow:hidden}
.stat{flex:1;display:flex;align-items:center;gap:12px;padding:6px 14px;min-height:0}
.stat+.stat{border-top:1px solid #16263f}
.stat svg{width:50px;height:50px;flex:0 0 auto}
.stat .l{font-size:19px;color:#e8eefc;font-weight:600}
.stat .v{font-size:32px;line-height:1.1}
.stat .v small{font-size:19px;font-style:normal;font-weight:700;margin-left:4px}
.sumwrap{flex:1;min-width:0;overflow:auto;display:flex;flex-direction:column;gap:10px;padding-right:4px}
.sumcard{display:flex;gap:16px;align-items:flex-start;border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:12px 18px}
.sumcard .dot{flex:0 0 14px;height:14px;border-radius:50%;margin-top:9px;background:var(--green);box-shadow:0 0 10px currentColor}
.sumcard.warn .dot{background:var(--yel2)}.sumcard.bad .dot{background:#ff2a3a}.sumcard.info .dot{background:#39cdfc}
.sumcard h5{margin:0;font-size:24px}
.sumcard p{margin:4px 0 0;font-size:20px;color:#c4d0e4;line-height:1.35}
.sessions{border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:12px 18px}
.sessions h5{margin:0 0 8px;font-size:23px}
.srow{display:flex;align-items:center;gap:12px;padding:8px 0;font-size:20px}
.srow+.srow{border-top:1px solid #16263f}
.srow .grow{flex:1;min-width:0}
.srow small{display:block;color:#9fb0c8;font-size:17px}
.tgl{display:flex;gap:8px;flex-wrap:wrap;position:absolute;left:8px;top:8px;z-index:3}

/* ============================================================
   SETTINGS
   ============================================================ */
.slist{position:absolute;inset:0;display:flex;flex-direction:column;gap:8px;overflow:auto}
.srowbtn{flex:1;min-height:76px;display:flex;align-items:center;gap:18px;padding:0 22px 0 18px;border-radius:16px;background:linear-gradient(180deg,#0b121d,#06090f);border:1.5px solid #1b3a6e;text-align:left}
.srowbtn .ic{flex:0 0 50px;height:50px;display:flex;align-items:center;justify-content:center;border-right:2px solid #22344f;padding-right:18px;margin-right:2px;width:68px}
.srowbtn .ic svg{width:44px;height:44px}
.srowbtn .t{flex:1;font-size:26px;font-weight:700}
.srowbtn .ch svg{width:30px;height:30px;color:#c2cbd9}
.opts{position:absolute;inset:0;overflow:auto;display:flex;flex-direction:column;gap:8px;padding-bottom:6px}
.opt{display:flex;align-items:center;gap:16px;padding:12px 20px;border-radius:14px;background:linear-gradient(180deg,#0b121d,#06090f);border:1.5px solid #1b3a6e;min-height:68px}
.opt .t{flex:1;font-size:23px;font-weight:700;line-height:1.25}
.opt .t small{display:block;font-size:17px;color:#9fb0c8;font-weight:500}
.opt .r{display:flex;align-items:center;gap:10px}
.opt .val{font-size:26px;min-width:90px;text-align:center;color:var(--yel2)}
.opt input[type=text]{width:240px;height:46px;border-radius:10px;border:1.5px solid #2a4a7c;background:#02050a;color:#fff;font-size:22px;padding:0 12px;-webkit-user-select:text;user-select:text}
.opt input[type=range]{width:300px;height:30px;accent-color:#2f8dff}
.sw{position:relative;width:76px;height:42px;border-radius:21px;background:#1a2538;border:2px solid #34507f;transition:background .2s}
.sw::after{content:"";position:absolute;left:3px;top:3px;width:32px;height:32px;border-radius:50%;background:#cfd8ea;transition:transform .2s}
.sw.on{background:#0a63f5;border-color:#6aa8ff}.sw.on::after{transform:translateX(34px);background:#fff}
.stepbtn{width:50px;height:46px;border-radius:12px;background:#0a1220;border:1.5px solid #2a4a7c;font-size:28px;font-weight:700}
.seg{display:flex;gap:6px;flex-wrap:wrap;justify-content:flex-end}
.seg button{min-height:44px;padding:0 18px;border-radius:12px;background:#0a1220;border:1.5px solid #213a63;font-size:20px;font-weight:700;color:#cfd8ea}
.seg button.on{background:#0a63f5;border-color:#6aa8ff;color:#fff}
.kv{display:flex;justify-content:space-between;gap:20px;font-size:22px;padding:8px 0}
.kv+.kv{border-top:1px solid #16263f}
.kv b{color:var(--yel2);font-weight:700;text-align:right}
.sub-h{font-size:21px;color:#8fb6ff;font-weight:700;padding:6px 6px 0}
.about{display:flex;flex-direction:column;align-items:center;padding:16px;gap:6px}
.about .logo{height:70px}
.note{font-size:17px;color:#9fb0c8;padding:2px 8px;line-height:1.4}

/* OTA / เฟิร์มแวร์ */
.hl{color:#ffe14a;font-weight:800}
.note.warn{color:#ffb020}.note.bad{color:#ff5a66}.note.good{color:#2cf53a}
.pbar{height:20px;border-radius:10px;background:#0a1018;border:1.5px solid #2a3d5c;overflow:hidden;margin:6px 8px}
.pbar>i{display:block;height:100%;width:0;background:linear-gradient(90deg,#0e7a2a,#2cf53a);transition:width .15s}

/* ============================================================
   วัดความเร็ว GPS (ระยะ 100-1000 ม.)
   ============================================================ */
.nb{font-size:17px}
.spd{position:absolute;inset:0;display:flex;gap:10px}
.spdL{flex:0 0 360px;display:flex;flex-direction:column;gap:8px;border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:10px 14px}
.spdBig{display:flex;align-items:baseline;gap:8px;justify-content:center}
.spdBig .num{font-size:96px;line-height:1;color:var(--yel)}
.spdBig small{font-size:26px;font-weight:700;color:#cfd8ea}
.spdRow{display:flex;gap:10px}.spdRow>div{flex:1;text-align:center;border-radius:10px;background:#0a1220;padding:4px}
.spdRow .l{font-size:17px;color:var(--dim)}.spdRow .num{font-size:36px;color:#fff}
.spdSt{font-size:16px;color:var(--dim);text-align:center}
.spdBtns{display:flex;gap:10px;margin-top:auto}.spdBtns .btn{flex:1;padding:0 8px}
.spd .chip{font-size:15px;padding:0 4px}
.spdR{flex:1;min-width:0;display:flex;flex-direction:column;gap:8px;overflow:auto}
.spdTbl{border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:6px 10px}
.spdTbl .hd,.spdTbl .rw{display:grid;grid-template-columns:1.3fr 1fr 1.2fr;align-items:center;padding:0 6px;font-size:19px;line-height:1.1}
.spdTbl .hd{color:var(--dim);font-size:17px}
.spdTbl .rw+.rw{border-top:1px solid #16263f}
.spdTbl .rw .a{font-weight:800}.spdTbl .rw small{display:block;font-size:12px;color:var(--dim2);font-weight:400}
.spdTbl .rw.cur{background:#0b2a66;border-radius:8px}
.spdTbl .rw.ok .t{color:var(--green)}.spdTbl .rw .t,.spdTbl .rw .v{font-family:inherit;font-weight:700}
.spdTbl .rw .v{color:var(--yel)}
.spdHist{border-radius:14px;border:1.5px solid #1b3a6e;background)NUIHTML"
R"NUIHTML(:#060a11;padding:8px 12px;font-size:17px;color:#c4d0e4}
.spdHist h5{margin:0 0 4px;font-size:19px;color:#fff}

/* ---------- หน้าต่างเลือกเกจบลูทูธ ---------- */
#blePk{position:absolute;inset:0;z-index:60;background:#000c;display:none;align-items:center;justify-content:center}
#blePk.show{display:flex}
#blePk .box{width:720px;max-width:94%;max-height:92%;display:flex;flex-direction:column;gap:10px;padding:20px 24px;border-radius:20px;background:#08101c;border:2px solid #2f6fe0}
#blePk .hd{display:flex;justify-content:space-between;align-items:baseline;font-size:28px}
#blePk .hd span{font-size:19px;color:var(--dim)}
#blePk .hint{font-size:19px;color:#9fe3a8}
#blePk .lst{flex:1;min-height:150px;overflow:auto;display:flex;flex-direction:column;gap:8px}
#blePk .dv{display:flex;align-items:center;gap:14px;padding:10px 16px;border-radius:14px;background:#0b121d;border:1.5px solid #1b3a6e}
#blePk .dv .n{flex:1;font-size:24px;font-weight:700}#blePk .dv .n small{display:block;font-size:15px;color:var(--dim2);font-weight:400}
#blePk .dv .rs{font-size:18px;color:var(--dim)}
#blePk .dv.gauge{border-color:#2cf53a}
#blePk .empty{padding:26px;text-align:center;font-size:20px;color:var(--dim);line-height:1.5}
#blePk .btns{display:flex;gap:12px;justify-content:flex-end}

.gpsCard{border-radius:14px;border:1.5px solid #1b3a6e;background:linear-gradient(180deg,#0a111c,#05080e);padding:6px 12px;font-size:16px;color:#c4d0e4}
.gpsCard .gh{display:flex;align-items:center;gap:8px;font-size:18px}
.gpsCard .gh i{width:11px;height:11px;border-radius:50%;background:var(--dim)}
.gpsCard .gh.ok i{background:var(--green);box-shadow:0 0 8px var(--green)}.gpsCard .gh.ok b{color:var(--green)}
.gpsCard .gh.wait i{background:var(--yel);animation:blink 1s infinite}.gpsCard .gh.wait b{color:var(--yel)}
.gpsCard .gh.bad i{background:#ff3b3b}.gpsCard .gh.bad b{color:#ff6b6b}
.gpsCard .gr{display:flex;justify-content:space-between;gap:8px;margin-top:2px}.gpsCard b{color:#fff}
.gpsCard .gb{display:flex;align-items:flex-end;gap:10px;margin-top:3px}
.gpsCard .sig{display:inline-flex;align-items:flex-end;gap:2px;height:22px}.gpsCard .sig u{width:5px;background:#1d2b44;border-radius:1px}.gpsCard .sig u.on{background:var(--green)}
.gpsCard .gs{display:flex;align-items:flex-end;gap:3px;height:32px;margin-top:4px}.gpsCard .gs u{width:8px;border-radius:2px;background:#2a4f8a}.gpsCard .gs u.use{background:var(--green)}
@keyframes blink{50%{opacity:.25}}

</style>
</head>
<body data-page="home">
<div id="stage"><div id="app">

  <!-- ===== แถบบน ===== -->
  <header id="top">
    <button id="btnBack" aria-label="กลับ"><span data-ic="back2"></span></button>
    <svg class="logo" viewBox="0 0 290 52" aria-label="Nui Racing">
      <defs><linearGradient id="lgR" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ff3b4a"/><stop offset="1" stop-color="#d1001a"/></linearGradient></defs>
      <g transform="translate(205 0) skewX(-18)">
        <rect x="0" y="2" width="86" height="5.5" fill="#e10a1f"/><rect x="0" y="7.5" width="86" height="5.5" fill="#fff"/>
        <rect x="0" y="13" width="86" height="8" fill="#2236c8"/><rect x="0" y="21" width="86" height="5.5" fill="#fff"/><rect x="0" y="26.5" width="86" height="5.5" fill="#e10a1f"/>
      </g>
      <text x="4" y="42" font-family="Arial Black,Impact,system-ui,sans-serif" font-weight="900" font-style="italic" font-size="38" fill="#fff" stroke="#000" stroke-width="1" paint-order="stroke">Nui</text>
      <text x="78" y="44" font-family="Arial Black,Impact,system-ui,sans-serif" font-weight="900" font-style="italic" font-size="39" fill="url(#lgR)" stroke="#fff" stroke-width="1.2" paint-order="stroke">Racing</text>
      <path d="M78 49 Q150 40 240 46" stroke="#e10a1f" stroke-width="3" fill="none" stroke-linecap="round"/>
    </svg>
    <div class="ttl" id="ttl"></div>

    <div class="topR" id="topR-home">
      <i id="ecuDot"></i><span id="ecuTxt">ECU : --</span>
      <span class="sep"></span>
      <span class="kline"><span data-ic="car"></span>K-Line</span>
      <span class="ic-bt" id="icLink"><span class="ico" data-ic="wifi"></span></span>
      <span class="ic-gps" id="icGps"><span class="ico" data-ic="nav"></span></span>
      <span id="clock">--:--</span>
      <button class="gearBtn" data-go="settings" aria-label="ตั้งค่า"><span data-ic="gear"></span></button>
    </div>
    <div class="topR" id="topR-af"><div class="afhead">RPM <b class="y" id="afRpm">0</b> <span style="margin:0 10px">|</span> TPS <b class="g" id="afTps">0.0%</b></div></div>
    <div class="topR" id="topR-drive">
      <div class="recPill idle" id="recPill"><i></i><span>REC</span></div>
      <button class="stopBtn" id="recStop">หยุด</button>
    </div>
  </header>

  <main id="views">

    <!-- ===== HOME ===== -->
    <section class="view on" id="v-home"><div class="home">
      <div class="t-dial"><svg id="dialSvg" viewBox="0 0 400 300" preserveAspectRatio="xMidYMid meet"></svg>
        <div class="ctr"><div class="rpmv num" id="hRpm">0</div><div class="rpml">RPM</div><div class="wot" id="hWot"><span>WOT</span></div></div></div>
      <div class="tile t-gps"><div class="tl"><span data-ic="sat"></span>GPS Speed</div><div class="tv"><span class="num c-w" id="hSpd">--</span><small>km/h</small></div></div>
      <div class="tile t-af"><div class="tl c-w"><span data-ic="fuel" style="color:#ffd400"></span>AF</div><div class="tv"><span class="num c-green" id="hAf">--</span></div></div>
      <div class="tile t-tps"><div class="tl"><span data-ic="tps" style="color:#ffd400"></span>TPS</div><div class="tv"><span class="num c-yel" id="hTps">--</span><small style="color:#ffd400">%</small></div></div>
      <div class="tile t-map"><div class="tl"><span data-ic="map" style="color:#37b8ff"></span>MAP</div><div class="tv"><span class="num c-w" id="hMap">--</span><small>kPa</small></div></div>
      <div class="tile t-eot"><div class="tl"><span data-ic="therm" style="color:#ff2a3a"></span>EOT</div><div class="tv"><span class="num c-w" id="hEot">--</span><small>°C</small></div></div>
      <div class="tile t-heat" id="tHeat"><div class="tl"><span data-ic="therm" style="color:#ff2a3a"></span>ความร้อนเครื่อง</div><div class="tv"><span class="num c-w" id="hEct">--</span><small>°C</small></div></div>
      <div class="tile t-lt"><div class="tl"><span data-ic="pulse" style="color:#36f902"></span>LTFT</div><div class="tv"><span class="num c-green" id="hLt">--</span></div></div>
      <div class="tile t-st"><div class="tl"><span data-ic="pulse" style="color:#39cdfc"></span>STFT</div><div class="tv"><span class="num c-cyan" id="hSt">--</span></div></div>
      <div class="tile t-spk"><div class="tl"><span data-ic="plug" style="color:#ffd400"></span>องศาจุดระเบิด</div><div class="tv"><span class="num c-w" id="hSpk">--</span><small>°</small></div></div>
      <div class="tile t-inj"><div class="tl"><span data-ic="inj" style="color:#ffd400"></span>องศาหัวฉีด</div><div class="tv"><span class="num c-w" id="hInj">--</span><small>µs</small></div></div>
      <div class="tile t-mode" id="tMode"><div class="tl"><span data-ic="chip" style="color:#d608f7"></span>MODE</div><div class="tv"><span class="num c-purp" id="hMode" style="font-size:40px">--</span></div></div>
    </div></section>

    <!-- ===== AF MAP ===== -->
    <section class="view" id="v-afmap"><div class="split">
      <div class="side" id="afSide">
        <button class="sb on" data-af="table">AF Table</button>
        <button class="sb" data-af="tps">TPS Graph</button>
        <button class="sb" data-af="rpm">RPM Graph</button>
        <button class="sb" data-af="3d">3D Map</button>
        <div class="sp"></div>
        <div class="mini">
          <div class="chips" id="afKind"><button class="chip on" data-k="afr">AF</button><button class="chip" data-k="inj">INJ</button><button class="chip" data-k="igt">IGT</button></div>
          <button class="btn sm red" id="afRec"><span data-ic="rec"></span><span id="afRecT">REC</span></button>
  )NUIHTML"
R"NUIHTML(        <button class="btn sm" id="afSave">บันทึกแมพ</button>
          <button class="btn sm ghost" id="afClr">ล้างแมพ</button>
        </div>
      </div>
      <div class="main">
        <div class="afwrap" id="afTable"></div>
        <div class="chartBox" id="afChartBox" style="display:none"><div class="pickrow" id="afPick"></div><canvas id="afCv"></canvas></div>
        <div class="afnote" id="afNote"></div>
      </div>
    </div></section>

    <!-- ===== DTC ===== -->
    <section class="view" id="v-dtc"><div class="split">
      <div class="side" id="dtcSide">
        <button class="sb on" data-dt="dtc">DTC</button>
        <button class="sb" data-dt="sens">Sensors</button>
        <button class="sb" data-dt="ft">Fuel Trim</button>
        <button class="sb" data-dt="o2">O2 Graph</button>
      </div>
      <div class="main" id="dtcPane">
        <div class="dtcmain" id="dtcTab-dtc">
          <div class="box">
            <div class="dtctop">
              <div class="dtcalert" id="dtcAlert"><span data-ic="warn"></span><span id="dtcAlertT">ยังไม่ได้อ่านรหัส</span></div>
              <div class="dtcbtns"><button class="btn sm ghost" id="dtcRead"><span data-ic="refresh"></span>อ่านรหัส</button><button class="btn" id="dtcClear"><span data-ic="trash"></span>ล้าง DTC</button></div>
            </div>
            <div class="dtclist" id="dtcList"></div>
          </div>
          <div class="box rt">
            <h4><span data-ic="check"></span>สถานะเซ็นเซอร์ (Realtime)</h4>
            <div class="rtgrid">
              <div class="rtcard">
                <div class="rtrow"><span>O2 Sensor</span><span><span class="num" id="rO2">--</span><small>V</small></span></div>
                <div class="rtrow"><span>ECT</span><span><span class="num" id="rEct">--</span><small>°C</small></span></div>
                <div class="rtrow"><span>IAT</span><span><span class="num" id="rIat">--</span><small>°C</small></span></div>
              </div>
              <div class="rtcard">
                <div class="rtrow"><span>MAP</span><span><span class="num" id="rMap">--</span><small>kPa</small></span></div>
                <div class="rtrow"><span>Battery</span><span><span class="num" id="rBat">--</span><small>V</small></span></div>
                <div class="rtrow"><span>Fuel Pump</span><span><span class="num" id="rPmp">--</span></span></div>
              </div>
            </div>
          </div>
        </div>
        <div class="dtcmain" id="dtcTab-sens" style="display:none"><div class="box" style="flex:1;overflow:auto" id="dtcSens"></div></div>
        <div class="dtcmain" id="dtcTab-ft" style="display:none"><div class="chartBox"><canvas id="ftCv"></canvas></div><div class="afnote"><span class="legend"><span><i style="background:#36f902"></i>LTFT</span><span><i style="background:#39cdfc"></i>STFT</span></span><span id="ftNow"></span></div></div>
        <div class="dtcmain" id="dtcTab-o2" style="display:none"><div class="chartBox"><canvas id="o2Cv"></canvas></div><div class="afnote"><span class="legend"><span><i style="background:#ffe500"></i>O2 (V)</span><span><i style="background:#39cdfc"></i>AF</span></span><span id="o2Now"></span></div></div>
      </div>
    </div></section>

    <!-- ===== SENSORS ===== -->
    <section class="view" id="v-sensors"><div class="sgrid" id="sGrid"></div></section>

    <!-- ===== ไล่รถ ===== -->
    <section class="view" id="v-drive"><div class="drv">
      <div class="tabs" id="drvTabs"><button class="tabb on" data-dv="run">ไล่รถ</button><button class="tabb" data-dv="graph">กราฟ</button><button class="tabb" data-dv="sum">สรุปอาการ</button></div>
      <div class="drvbody on" id="dv-run">
        <div class="stats">
          <div class="stat"><span data-ic="flag" style="color:#ffd400"></span><div><div class="l">ความเร็วสูงสุด</div><div class="v num c-yel"><span id="dMaxSpd">--</span><small>km/h</small></div></div></div>
          <div class="stat"><span data-ic="dial" style="color:#ff9a1f"></span><div><div class="l">RPM สูงสุด</div><div class="v num c-yel"><span id="dMaxRpm">--</span><small>rpm</small></div></div></div>
          <div class="stat"><span data-ic="pulse" style="color:#39cdfc"></span><div><div class="l">AF เฉลี่ย</div><div class="v num c-cyan"><span id="dAvgAf">--</span></div></div></div>
          <div class="stat"><span data-ic="therm" style="color:#ff2a3a"></span><div><div class="l">อุณหภูมิสูงสุด</div><div class="v num c-red"><span id="dMaxT">--</span><small>°C</small></div></div></div>
        </div>
        <div class="chartBox"><canvas id="drvCv"></canvas></div>
      </div>
      <div class="drvbody" id="dv-graph">
        <div class="chartBox"><div class="tgl" id="gTgl"></div><canvas id="drvCv2"></canvas></div>
      </div>
      <div class="drvbody" id="dv-sum"><div class="sumwrap" id="sumWrap"></div></div>
    </div></section>

    <!-- ===== วัดความเร็ว GPS ===== -->
    <section class="view" id="v-speed"><div class="spd">
      <div class="spdL">
        <div class="spdBig"><span class="num" id="spV">--</span><small id="spU">km/h</small></div>
        <div class="spdRow"><div><div class="l">ระยะ</div><div class="num" id="spD">0</div></div><div><div class="l">เวลา</div><div class="num" id="spT">0.00</div></div></div>
        <div class="spdSt" id="spSt">GPS: --</div>
        <div class="chips" id="spUnit"><button class="chip" data-u="kmh">km/h</button><button class="chip" data-u="ms">m/s</button><button class="chip" data-u="fts">ft/s</button><button class="chip" data-u="mph">mph</button></div>
        <div class="chips" id="spDU"><button class="chip" data-du="m">เมตร (m)</button><button class="chip" data-du="ft">ฟุต (ft)</button></div>
        <div class="chips" id="spMode"><button class="chip" data-md="stand">ออกตัวจากหยุดนิ่ง</button><button class="chip" data-md="roll">เริ่มทันที (ฟุตต่อฟุต)</button></div>
        <div class="spdBtns"><button class="btn grn" id="spGo">เริ่มวัด</button><button class="btn ghost" id="spRst">รีเซ็ต</button></div>
      </div>
      <div class="spdR">
        <div class="gpsCard" id="spGps"></div>
        <div class="spdTbl" id="spTbl"></div>
        <div class="spdHist" id="spHist"></div>
      </div>
    </div></section>

    <!-- ===== ตั้งค่า ===== -->
    <section class="view" id="v-settings">
      <div class="slist" id="setList">
        <button class="srowbtn" data-set="ui"><span class="ic"><span data-ic="gear"></span></span><span class="t">ตั้งค่าการแสดงผล (UI)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="log"><span class="ic"><span data-ic="sliders"></span></span><span class="t">ตั้งค่าการเก็บข้อมูล / Log</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="veh"><span class="ic"><span data-ic="car"></span></span><span class="t">เลือกโมเดลรถ / โปรโตคอล</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="conn"><span class="ic" style="color:#1e8bff"><span data-ic="wifi"></span></span><span class="t">การเชื่อมต่อ ECU / เกจ (Wi-Fi)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="alert"><span class="ic" style="color:#1e90ff"><span data-ic="bell"></span></span><span class="t">แจ้งเตือน (เตือนความร้อน/น้ำมันหนา)</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="fw"><span class="ic" style="color:#2cf53a"><span data-ic="gear"></span></span><span class="t">เฟิร์มแวร์เกจ / อัปเดต OTA</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="logo"><span class="ic" style="color:#ffb020"><span data-ic="gear"></span></span><span class="t">โลโก้หน้าบูตของเกจ</span><span class="ch" data-ic="chev"></span></button>
        <button class="srowbtn" data-set="about"><span class="ic" style="color:#1e90ff"><span data-ic="info"></span></span><span class="t">เกี่ยวกับแอป</span><span class="ch" data-ic="che)NUIHTML"
R"NUIHTML(v"></span></button>
      </div>
      <div class="opts" id="setOpts" style="display:none"></div>
      <input type="file" id="lgFile" accept="image/*" style="display:none">
      <input type="file" id="fwFile" accept=".bin,application/octet-stream" style="display:none">
    </section>

  </main>

  <!-- ===== แถบเมนูล่าง ===== -->
  <nav id="nav">
    <button class="nb on" data-go="home"><span data-ic="home"></span>Home</button>
    <button class="nb" data-go="afmap"><span data-ic="bars"></span>AF Map</button>
    <button class="nb" data-go="dtc"><span data-ic="warn"></span>DTC<span class="badge" id="dtcBadge">0</span></button>
    <button class="nb" data-go="sensors"><span data-ic="pulse"></span>Sensors</button>
    <button class="nb" data-go="drive"><span data-ic="car"></span>ไล่รถ</button>
    <button class="nb" data-go="speed"><span data-ic="nav"></span>วัดความเร็ว</button>
    <button class="nb" data-go="settings"><span data-ic="gear"></span>ตั้งค่า</button>
  </nav>

  <div id="alertbar"></div>
  <div id="banner"><span id="banMsg"></span><button id="banBtn">ลองใหม่</button><button id="banSim" style="background:#233">โหมดจำลอง</button></div>
  <div id="toast"></div>
  <div id="blePk"><div class="box">
    <div class="hd"><b>เลือกเกจ (บลูทูธ)</b><span id="bpSt">กำลังสแกน…</span></div>
    <div class="hint">ไม่ต้องจับคู่ในตั้งค่ามือถือ และไม่ต้องใส่รหัส — แตะ “เชื่อมต่อ” ที่เกจของคุณได้เลย</div>
    <div class="lst" id="bpList"></div>
    <div class="btns"><button class="btn sm ghost" id="bpAll">แสดงทุกอุปกรณ์</button><button class="btn sm" id="bpScan">สแกนใหม่</button><button class="btn sm ghost" id="bpClose">ปิด</button></div>
  </div></div>
  <div id="modal"><div class="box"><div class="msg" id="mdMsg"></div><div class="btns"><button class="btn ghost" id="mdNo">ยกเลิก</button><button class="btn red" id="mdYes">ยืนยัน</button></div></div></div>
</div></div>
<script>
/* ============================================================
   Nui Racing app — แกนหลัก : ค่าตั้ง, การเชื่อมต่อเกจ, จำลอง, GPS, บันทึก, แจ้งเตือน
   เกจส่งมาแต่ "ค่า" (JSON ผ่าน WebSocket) ; หน้าจอทั้งหมดวาดบนมือถือเอง
   ============================================================ */
"use strict";
const $ = (s, r) => (r || document).querySelector(s);
const $$ = (s, r) => Array.from((r || document).querySelectorAll(s));
const clamp = (v, a, b) => v < a ? a : v > b ? b : v;
const isNum = v => typeof v === "number" && isFinite(v);
const LS = {
  get(k) { try { return localStorage.getItem(k); } catch (e) { return null; } },
  set(k, v) { try { localStorage.setItem(k, v); return true; } catch (e) { return false; } },
  del(k) { try { localStorage.removeItem(k); } catch (e) {} }
};
const QS = new URLSearchParams(location.search);

/* ---------- ไอคอน (SVG เส้น) ---------- */
const IC = {
  back2: '<path d="M12 5l-7 7 7 7M21 5l-7 7 7 7" stroke-width="2.8"/>',
  chev: '<path d="M9 5l7 7-7 7" stroke-width="2.4"/>',
  home: '<path d="M2.5 11.5L12 3l9.5 8.5" stroke-width="2.4"/><path d="M5 10.5V21h5v-6h4v6h5V10.5L12 4z" fill="currentColor" stroke="none"/>',
  bars: '<path d="M5 20v-8M10 20V7M15 20v-6M20 20V4" stroke-width="3.6"/>',
  warn: '<path d="M12 2.8L1.8 20.8h20.4z" fill="currentColor" stroke="currentColor" stroke-width="1.6"/><path d="M12 9v6M12 17.7v.3" stroke="#fff" stroke-width="2.4"/>',
  pulse: '<path d="M1.5 12.5h5l2.2-6.5 4 12.5 3-9 1.6 3H22.5" stroke-width="2.2"/>',
  car: '<path d="M3.5 14.5l2-6c.3-1 1.2-1.7 2.3-1.7h8.4c1.1 0 2 .7 2.3 1.7l2 6" stroke-width="2"/><rect x="2.5" y="13.5" width="19" height="6" rx="2.2" fill="currentColor" stroke="none"/><circle cx="7" cy="16.5" r="1.4" fill="#000" stroke="none"/><circle cx="17" cy="16.5" r="1.4" fill="#000" stroke="none"/><path d="M5 21v1.5M19 21v1.5" stroke-width="2.4"/>',
  gear: '<circle cx="12" cy="12" r="6.6" stroke-width="3.2"/><circle cx="12" cy="12" r="2.4" fill="currentColor" stroke="none"/><path d="M12 1.8v3M12 19.2v3M1.8 12h3M19.2 12h3M4.8 4.8l2.1 2.1M17.1 17.1l2.1 2.1M19.2 4.8l-2.1 2.1M6.9 17.1l-2.1 2.1" stroke-width="3.4"/>',
  sliders: '<path d="M3 6h18M3 12h18M3 18h18" stroke-width="2"/><rect x="14" y="3.6" width="4" height="4.8" rx="1" fill="currentColor"/><rect x="6" y="9.6" width="4" height="4.8" rx="1" fill="currentColor"/><rect x="12" y="15.6" width="4" height="4.8" rx="1" fill="currentColor"/>',
  wifi: '<path d="M2 9a14.5 14.5 0 0120 0M5.2 12.6a10 10 0 0113.6 0M8.5 16.2a5.2 5.2 0 017 0" stroke-width="2.4"/><circle cx="12" cy="19.6" r="1.6" fill="currentColor" stroke="none"/>',
  bell: '<path d="M5.5 17.5V11a6.5 6.5 0 0113 0v6.5l2 2h-17z" fill="currentColor" stroke="none"/><path d="M9.5 21.4a2.6 2.6 0 005 0" stroke-width="2.2"/><path d="M12 2.3v1.6" stroke-width="2.2"/>',
  info: '<circle cx="12" cy="12" r="10.4" fill="currentColor" stroke="none"/><path d="M12 10.6v6.4M12 7v.5" stroke="#fff" stroke-width="2.6"/>',
  sat: '<g transform="rotate(-45 12 12)"><rect x="9.3" y="8.6" width="5.4" height="6.8" rx="1" fill="currentColor"/><rect x="1.6" y="8.6" width="6" height="6.8" rx=".6"/><rect x="16.4" y="8.6" width="6" height="6.8" rx=".6"/><path d="M7.6 12h1.7M14.7 12h1.7M12 8.6V6" /></g><path d="M5 19.5a7 7 0 004.4 1.6M3 16.3a10 10 0 007 5" stroke-width="1.6" opacity=".8"/>',
  fuel: '<rect x="4" y="3" width="10" height="18" rx="1.8" fill="currentColor" stroke="none"/><rect x="6.2" y="5.6" width="5.6" height="4" fill="#000" stroke="none"/><path d="M14 9h3l2.4 2.4V18a1.7 1.7 0 003.4 0V9.2l-3.4-3.4" stroke-width="2"/><path d="M3 21.5h12" stroke-width="2"/>',
  tps: '<path d="M2.8 16.5a9.4 9.4 0 0118.4 0" stroke-width="2.4"/><path d="M12 16.5l4.4-6.4" stroke-width="2.8"/><circle cx="12" cy="16.5" r="2" fill="currentColor"/><path d="M5.6 11.8l1.4 1M12 7v1.6M18.4 11.8l-1.4 1" stroke-width="1.8"/>',
  map: '<path d="M3 18.5a9.5 9.5 0 1118 0" stroke-width="2.6"/><path d="M12 18.5l5.2-6" stroke-width="2.8"/><circle cx="12" cy="18.5" r="2" fill="currentColor"/><path d="M5 13l1.6 1M8.5 8.4l1 1.5M15.5 8.4l-1 1.5" stroke-width="1.8"/>',
  therm: '<path d="M9.5 14.2V5a2.5 2.5 0 015 0v9.2a4.6 4.6 0 11-5 0z" stroke-width="2.2"/><circle cx="12" cy="17.6" r="2.6" fill="currentColor" stroke="none"/><path d="M12 8v9" stroke-width="2.4"/><path d="M17.4 5.5h3M17.4 8.5h2" stroke-width="1.8"/>',
  plug: '<path d="M10.6 2L4.5 13.6h5.6L8.6 22l10-13.4h-6z" fill="currentColor" stroke="none"/>',
  inj: '<rect x="7.4" y="2.6" width="9.2" height="5.4" rx="1" fill="currentColor" stroke="none"/><path d="M9 8v6.4L12 20l3-5.6V8" fill="currentColor" stroke="none"/><path d="M12 20.6V23" stroke-width="2.4"/><path d="M3.5 5h3.4M17.1 5h3.4" stroke-width="2.4"/>',
  chip: '<rect x="6" y="6" width="12" height="12" rx="1.6" stroke-width="2.2"/><rect x="9.6" y="9.6" width="4.8" height="4.8" fill="currentColor" stroke="none"/><path d="M9 2.4v3.4M15 2.4v3.4M9 18.2v3.4M15 18.2v3.4M2.4 9h3.4M2.4 15h3.4M18.2 9h3.4M18.2 15h3.4" stroke-width="2"/>',
  flag: '<path d="M3.5 22V2.5" stroke-width="2.4"/><path d="M4.5 3.5h16v11.5h-16z" stroke-width="1.6"/><path d="M4.5 3.5h4v3.8h-4zM12.5 3.5h4v3.8h-4zM8.5 7.3h4v3.9h-4zM16.5 7.3h4v3.9h-4zM4.5 11.2h4v3.8h-4zM12.5 11.2h4v3.8h-4z" fill="currentColor" stroke="none"/>',
  dial: '<path d="M2.6 18.4a9.8 9.8 0 1118.8 0" stroke-width="2.4"/><path d="M12 18.4l4.6-6.6" stroke-width="2.8"/><circle cx="12" cy="18.4" r="1.9" fill="currentColor"/><path d="M4.4 12.4l1.5.8M12 6.6v1.6M19.6 12.4l-1.5.8" stroke-width="1.8"/>',
  nav: '<path d="M2.5 11.2L21.5 2.5l-8.7 19-2.2-8.1z" fill="currentColor" stroke="none"/>',
  trash: '<path d="M3.5 6.5h17M9 6.5V3.5h6v3M5.7 6.5l1 14.3h10.6l1-14.3M10 10.5v6.5M14 10.5v6.5" stroke-width="2"/>',
  check: '<path d="M3.5 12.4l5.6 5.6L20.5 6" stroke-width="3.6"/>',
  refresh: '<path d="M20 11.5A8 8 0 006.4 6.2L4 8.6M4 3.8v5h5M4 12.5a8 8 0 0013.6 5.3L20 15.4M20 20.2v-5h-5" stroke-width="2.2"/>',
  rec: '<circle cx="12" cy="12" r="6.4" fill="currentColor" stroke="none"/>'
};
function svgIcon(n) { return '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin)NUIHTML"
R"NUIHTML(="round" stroke-width="2">' + (IC[n] || "") + "</svg>"; }
function injectIcons(root) { $$("[data-ic]", root).forEach(e => { if (!e.dataset.done) { e.innerHTML = svgIcon(e.dataset.ic); e.dataset.done = 1; if (e.tagName === "SPAN") e.style.display = "inline-flex"; } }); }

/* ---------- ค่าตั้งของแอป (จำในมือถือ) ---------- */
const DEF = {
  ip: "", tr: "", bleId: "", gps: true, wake: true, sim: false,
  redStart: 7000, rpmMax: 12000,
  vib: true, beep: true,
  afLeanOn: true, afLean: 16.5, afRichOn: true, afRich: 11.0, battOn: true, battLow: 11.8,
  logHz: 2, logMax: 20, autoRec: false,
  spU: "kmh", spDU: "m", spMd: "stand"
};
let cfg = Object.assign({}, DEF);
function saveCfgEarly() { try { localStorage.setItem("nui.cfg", JSON.stringify(cfg)); } catch (e) {} }
try { Object.assign(cfg, JSON.parse(LS.get("nui.cfg") || "{}")); } catch (e) {}
if (!cfg.v) { cfg.v = 2; if (window.Capacitor && Capacitor.isNativePlatform && Capacitor.isNativePlatform()) cfg.tr = ""; saveCfgEarly(); }
if (QS.get("sim") === "1") cfg.sim = true;
if (QS.get("sim") === "0") cfg.sim = false;
const NATIVE = !!(window.Capacitor && Capacitor.isNativePlatform && Capacitor.isNativePlatform());
const transport = () => cfg.tr || (NATIVE ? "ble" : "wifi");      // ในแอปมือถือใช้บลูทูธเป็นหลัก ; เปิดผ่านเบราว์เซอร์ใช้ Wi-Fi
const STILL = QS.get("still") === "1";                 // โหมดภาพนิ่ง (ใช้ทำภาพตัวอย่าง)
function saveCfg() { LS.set("nui.cfg", JSON.stringify(cfg)); }

/* ---------- สถานะรวม ---------- */
const S = {
  link: "off",            // off | connecting | on
  live: null, liveT: 0,   // ค่าสดล่าสุดจากเกจ
  st: {},                 // สถานะ/ค่าตั้งของเกจ
  dtc: null, map: null,
  page: "home",
  hist: [],               // ประวัติ 60 วินาทีสำหรับกราฟ (ทุก 200 ms)
  gps: { kmh: null, t: 0, state: "off", acc: null },
  gnss: null,
  dirty: true
};
const nowMs = () => Date.now();
const live = () => (S.live && nowMs() - S.liveT < 2500 && (S.live.s === 2 || S.live.s === 3)) ? S.live : null;  // null = ยังไม่มีข้อมูลจาก ECU
const tpsPct = L => clamp((L.tps || 0) / 72.5 * 100, 0, 100);
const gpsKmh = () => (S.gps.kmh != null && nowMs() - S.gps.t < 8000) ? S.gps.kmh : null;   // ค้างค่าล่าสุด 6 วินาที กัน GPS ขาดช่วงสั้น ๆ
const trimPct = r => (r - 1) * 100;

/* ---------- ตัวช่วยตกแต่งตัวเลข ---------- */
const fx = (v, d) => isNum(v) ? v.toFixed(d) : "--";
const sgn = (v, d) => isNum(v) ? (v >= 0 ? "+" : "") + v.toFixed(d) : "--";
const pad2 = n => (n < 10 ? "0" : "") + n;
const fmtDur = s => pad2(Math.floor(s / 60)) + ":" + pad2(Math.floor(s % 60));
function afColor(a) {
  if (!(a > 1)) return "#6b7c96";
  if (a < 11.8) return "#ff2a3a";
  if (a < 12.6) return "#ffd400";
  if (a <= 15.5) return "#2cf53a";
  if (a <= 17) return "#ffd400";
  return "#ff9a1f";
}
/* สีช่องตาราง AF : น้ำเงิน (จาง/บาง) -> เขียว -> เหลือง -> ส้ม -> แดง (หนา) ตามภาพ */
const AF_STOPS = [[15.0, [10, 77, 255]], [14.5, [10, 140, 255]], [14.2, [0, 200, 216]], [14.0, [31, 209, 138]], [13.6, [63, 221, 29]],
  [13.2, [155, 225, 10]], [12.8, [232, 225, 0]], [12.4, [255, 200, 0]], [12.0, [255, 160, 0]], [11.5, [255, 122, 0]],
  [11.0, [255, 80, 8]], [10.5, [245, 26, 16]], [10.0, [230, 0, 24]]];
function afCellColor(a) {
  if (a >= AF_STOPS[0][0]) return "rgb(" + AF_STOPS[0][1].join(",") + ")";
  for (let i = 1; i < AF_STOPS.length; i++) {
    if (a >= AF_STOPS[i][0]) {
      const A = AF_STOPS[i - 1], B = AF_STOPS[i], t = (A[0] - a) / (A[0] - B[0]);
      return "rgb(" + [0, 1, 2].map(k => Math.round(A[1][k] + (B[1][k] - A[1][k]) * t)).join(",") + ")";
    }
  }
  return "rgb(" + AF_STOPS[AF_STOPS.length - 1][1].join(",") + ")";
}
function igtCellColor(v) { const t = clamp((v - 0) / 40, 0, 1); return "hsl(" + Math.round(220 - 220 * t) + ",90%,52%)"; }
function injCellColor(v) { const t = clamp((v - 1) / 9, 0, 1); return "hsl(" + Math.round(200 - 200 * t) + ",90%,52%)"; }

/* ---------- เลย์เอาต์ : ปรับความสูง 720 หน่วยให้พอดีจอ ---------- */
const appEl = $("#app");
let APPSCALE = 1;
function layout() {
  const iw = innerWidth, ih = innerHeight, portrait = ih > iw;
  const aw = portrait ? ih : iw, ah = portrait ? iw : ih;
  let s = ah / 720, w = aw / s;
  if (w < 1000) { w = 1000; s = aw / 1000; }
  APPSCALE = s;
  document.documentElement.style.setProperty("--s", s);
  appEl.style.width = w + "px";
  appEl.style.height = (ah / s) + "px";
  appEl.style.transform = portrait ? "translate(" + iw + "px,0) rotate(90deg) scale(" + s + ")" : "scale(" + s + ")";
  S.dirty = true;
  if (window.onRelayout) window.onRelayout();
}
addEventListener("resize", layout);
addEventListener("orientationchange", () => setTimeout(layout, 150));

/* ---------- ข้อความ/กล่องยืนยัน ---------- */
let toastT = null;
function toast(msg, ms) {
  const t = $("#toast"); t.textContent = msg; t.classList.add("show");
  clearTimeout(toastT); toastT = setTimeout(() => t.classList.remove("show"), ms || 2200);
}
function confirmBox(msg, yesLabel) {
  return new Promise(res => {
    const m = $("#modal"); $("#mdMsg").textContent = msg; $("#mdYes").textContent = yesLabel || "ยืนยัน";
    m.classList.add("show");
    const done = v => { m.classList.remove("show"); $("#mdYes").onclick = $("#mdNo").onclick = null; res(v); };
    $("#mdYes").onclick = () => done(true); $("#mdNo").onclick = () => done(false);
  });
}

/* ============================================================
   การเชื่อมต่อเกจ (WebSocket)  ws://<ip>:81/
   ============================================================ */
let ws = null, retryT = null, simTimer = null;
function host() {
  if (cfg.ip) return cfg.ip;
  const l = location.hostname;
  if (/^\d+\.\d+\.\d+\.\d+$/.test(l) && l !== "127.0.0.1") return l;      // เปิดหน้านี้จาก http://192.168.4.1 ของเกจโดยตรง
  return "192.168.4.1";
}
function send(s) { if (cfg.sim) return simCmd(s), true; if (transport() === "ble") return bleWrite(s); if (ws && ws.readyState === 1) { ws.send(s); return true; } return false; }
function setLink(v) { if (S.link !== v) { S.link = v; S.dirty = true; updateBanner(); } }
/* ============================================================
   บลูทูธ (BLE) — ช่องทางหลักกับเกจ ใช้ปลั๊กอิน @capacitor-community/bluetooth-le (เรียกผ่าน Capacitor.registerPlugin)
   โปรโตคอล: ดู src/ble.h ของเฟิร์มแวร์ (chunk + เฟรมค่าสดไบนารี 35 ไบต์)
   ============================================================ */
/* ตัวบันทึกขั้นตอน: จดไว้ก่อนเรียกฟังก์ชันของระบบ (บลูทูธ/GPS) ถ้าแอปเด้งออกภายใน 10 วินาทีหลังขั้นนั้น เปิดแอปครั้งต่อไปจะบอกว่าหยุดตอนขั้นไหน (ไม่ต้องต่อคอม) */
let stepT = null;
function stepMark(n) { try { localStorage.setItem("nui_step", n + " @" + new Date().toTimeString().slice(0, 8)); } catch (e) {} clearTimeout(stepT); stepT = setTimeout(() => { try { localStorage.removeItem("nui_step"); } catch (e) {} }, 10000); }
const LAST_STOP = (() => { try { const v = localStorage.getItem("nui_step") || ""; localStorage.removeItem("nui_step"); return v; } catch (e) { return ""; } })();
// ถ้าแอปเพิ่งเด้งตอนบลูทูธ/GPS: ไม่ต่อเกจอัตโนมัติรอบนี้ (กันเด้งวนซ้ำ) จนกว่าผู้ใช้จะกด "ลองใหม่" ที่แถบด้านบน
let HOLD = !!LAST_STOP && /^(ble|gps):/.test(LAST_STOP);
if (LAST_STOP) setTimeout(() => toast("ครั้งก่อนแอปหยุดทำงานตอนขั้น: " + LAST_STOP, 9000), 1500);
/* สาเหตุที่ระบบ Android รายงานตอนแอปหยุดทำงาน (MainActivity จดไว้ แล้วส่งมาเก็บใน localStorage ตอนเปิดแอปครั้งถัดไป) -> แสดงให้อ่าน/ถ่ายรูปส่งได้ */
window.nuiShowCrash = function () {
  let t = ""; try { t = localStorage.getItem("nui_native_crash") || ""; localStorage.removeItem("nui_native_crash"); } catch (e) {}
  if (!t) return;
  const all = t.split("\n").map(x => x.trim()).filter(Boolean);
  let ci = -1; all.forEach((x, i) => { if (/^Caused by/.test(x)) ci = i; });          // สาเหตุลึกสุด = "Caused by" ตัวสุดท้าย
  const deep = ci >= 0 ? all.slice(ci, ci + 9) : all.slice(0, 9);                    // หัว exception + 8 เฟรมแรก (บอกว่าพังที่เมธอดไหน)
  const txt = deep.map(x => x.slice(0, 170)).join("\n") + "\n— — —\n" + all.filter(x => /bluetooth|capacitorjs|community/)NUIHTML"
R"NUIHTML(i.test(x)).slice(0, 6).map(x => x.slice(0, 170)).join("\n");
  const m = $("#mdMsg"); if (m) { m.style.whiteSpace = "pre-wrap"; m.style.textAlign = "left"; m.style.fontSize = "15px"; m.style.maxHeight = "70vh"; m.style.overflow = "auto"; m.style.wordBreak = "break-all"; }
  confirmBox("แอปหยุดทำงานรอบก่อน — สาเหตุ (ถ่ายภาพหน้าจอนี้ส่งมา):\n" + txt, "ตกลง");
};
setTimeout(() => { try { window.nuiShowCrash(); } catch (e) {} }, 2500);
const BLE = { svc: "7a6f0001-2f4a-4b8e-9c3d-4e5549474147", tx: "7a6f0002-2f4a-4b8e-9c3d-4e5549474147", rx: "7a6f0003-2f4a-4b8e-9c3d-4e5549474147",
  P: null, id: null, on: false, buf: [], active: false, exp: 0, q: [], busy: false, lsn: [], log: [], gen: 0, fails: 0, got: 0, err: "", packed: false, bonded: null, bonding: false };
// ปลั๊กอิน BluetoothLe ส่ง/รับค่าเป็นสตริง hex คั่นด้วยช่องว่าง ("0a 1b 2c") -> อ่านแบบตัดช่องว่างทิ้งก่อน (รับได้ทั้งสองแบบ) และเขียนแบบคั่นช่องว่าง
const hex2u8 = h => { h = String(h || "").replace(/[^0-9a-fA-F]/g, ""); const n = h.length >> 1, o = new Uint8Array(n); for (let i = 0; i < n; i++) o[i] = parseInt(h.substr(i * 2, 2), 16); return o; };
const u82hex = u => Array.from(u, b => (b < 16 ? "0" : "") + b.toString(16)).join(" ");
function bleLog(m) { const d = new Date(); BLE.log.push(pad2(d.getMinutes()) + ":" + pad2(d.getSeconds()) + " " + m); if (BLE.log.length > 8) BLE.log.shift(); S.dirty = true; }
function blePlugin() {                                              // หน้าเว็บนี้ไม่ได้โหลด capacitor.js เอง -> บางเครื่องไม่มี Capacitor.registerPlugin : ลองอ่านจาก Capacitor.Plugins (ทางเดียวกับ GPS) ก่อน แล้วค่อย registerPlugin
  if (!BLE.P && NATIVE) {
    const C = window.Capacitor;
    try { if (C.Plugins && C.Plugins.BluetoothLe) BLE.P = C.Plugins.BluetoothLe; } catch (e) {}
    if (!BLE.P && C.registerPlugin) { try { BLE.P = C.registerPlugin("BluetoothLe"); } catch (e) {} }
  }
  return BLE.P;
}
function blePluginWhy() { const C = window.Capacitor || {}; let k = ""; try { k = Object.keys(C.Plugins || {}).join(","); } catch (e) {} return "NATIVE=" + (NATIVE ? 1 : 0) + " registerPlugin=" + (C.registerPlugin ? 1 : 0) + " Plugins=[" + k + "]"; }
function bleCleanup() {
  BLE.on = false; BLE.active = false; BLE.buf = []; BLE.q = []; BLE.busy = false;
  BLE.lsn.forEach(l => { try { l.remove(); } catch (e) {} }); BLE.lsn = [];
}
function bleDisconnect() {
  BLE.gen++; const id = BLE.id; bleCleanup(); BLE.id = null;
  if (id && BLE.P) { try { BLE.P.disconnect({ deviceId: id }); } catch (e) {} }
}
async function bleConnect() {
  const P = blePlugin(), gen = ++BLE.gen;
  clearTimeout(retryT); bleCleanup();
  if (!P) {
    setLink("off");
    if (NATIVE) { BLE.err = "ไม่พบปลั๊กอินบลูทูธในแอป " + blePluginWhy(); bleLog("ไม่พบปลั๊กอิน BluetoothLe"); toast("แอปนี้ไม่มีปลั๊กอินบลูทูธ — ติดตั้ง APK ที่ build ใหม่ (ดูรายละเอียดในตั้งค่า > การเชื่อมต่อ)", 6000); }
    else toast("บลูทูธใช้ได้เฉพาะในแอปมือถือ (ถ้าเปิดจากเบราว์เซอร์ ให้เลือก Wi-Fi)", 4000);
    S.dirty = true; return;
  }
  setLink("connecting");
  let step = "initialize"; bleLog("เริ่มต่อบลูทูธ");
  try {
    stepMark("ble:initialize"); await P.initialize({ androidNeverForLocation: false });
    step = "เลือกเกจ"; bleLog("ขอสิทธิ์/เปิดบลูทูธ ผ่าน");
    let id = cfg.bleId;
    if (!id) { id = await bleBondedGauge(P); if (id) { cfg.bleId = id; saveCfg(); bleLog("พบเกจที่จับคู่ไว้ในเครื่อง — เลือกให้อัตโนมัติ"); } }
    if (!id) { bleCleanup(); setLink("off"); bleLog("ยังไม่ได้เลือกเกจ — เปิดหน้าต่างเลือกเกจ"); if (!BP.on) blePick(); return; }
    if (gen !== BLE.gen) return;
    BLE.id = id;
    step = "ต่อ GATT"; bleLog("เลือกเกจแล้ว กำลังต่อ…");
    try { await P.disconnect({ deviceId: id }); } catch (e) {}                 // ล้างการเชื่อมต่อค้างจากรอบก่อน (กัน error 133 บน Android)
    await new Promise(r => setTimeout(r, 400));
    BLE.lsn.push(await P.addListener("disconnected|" + id, () => {
      if (gen !== BLE.gen) return;
      bleCleanup(); setLink("off"); S.live = null; retryT = setTimeout(connect, 1500);
    }));
    stepMark("ble:connect"); await P.connect({ deviceId: id, timeout: 20000 });
    step = "ตั้งค่าการแจ้งข้อมูล"; bleLog("ต่อ GATT สำเร็จ");
    if (gen !== BLE.gen) return;
    stepMark("ble:priority"); try { await P.requestConnectionPriority({ deviceId: id, connectionPriority: 1 }); } catch (e) {}       // ช่วงเชื่อมต่อถี่ = ส่งค่าสดลื่นขึ้น
    stepMark("ble:listen"); BLE.lsn.push(await P.addListener("notification|" + id + "|" + BLE.svc + "|" + BLE.tx, ev => bleChunk(hex2u8((ev && ev.value) || ""))));
    stepMark("ble:startNotify"); await P.startNotifications({ deviceId: id, service: BLE.svc, characteristic: BLE.tx });
    bleLog("เปิดรับข้อมูลสำเร็จ รอข้อมูลจากเกจ"); BLE.on = true; BLE.fails = 0; BLE.got = 0; BLE.err = "";        // รอข้อความ hello จากเกจ -> setLink("on")
    setTimeout(() => { if (gen === BLE.gen && BLE.on && !BLE.got) bleWrite("Q s"); }, 1500);          // ไม่เห็น hello: ขอสถานะเอง
    setTimeout(() => { if (gen === BLE.gen && BLE.on && !BLE.got) { BLE.err = "ต่อบลูทูธได้ แต่ยังไม่ได้รับข้อมูลจากเกจ"; toast(BLE.err, 5000); S.dirty = true; } }, 7000);
  } catch (e) {
    if (gen !== BLE.gen) return;
    const m = String((e && (e.message || e)) || "");
    bleLog("พลาดที่ขั้น " + step + ": " + m.slice(0, 50)); BLE.err = ("[" + step + "] " + (m || "ต่อไม่สำเร็จ")).slice(0, 110); S.dirty = true;
    if (!/cancel|dismiss|no device selected/i.test(m) && BLE.fails % 2 === 0) toast("บลูทูธ: " + BLE.err, 5000);
    bleCleanup(); setLink("off"); S.live = null;
    if (/cancel|dismiss|no device selected/i.test(m)) { cfg.bleId = ""; saveCfg(); toast("ยังไม่ได้เลือกเกจ — กด “เชื่อมต่อใหม่”", 3000); return; }
    if (++BLE.fails >= 4) { cfg.bleId = ""; saveCfg(); BLE.fails = 0; }      // เกจเปลี่ยนเครื่อง/จำค่าเก่าไม่ได้: ให้เลือกใหม่
    retryT = setTimeout(connect, 2500);
  }
}
function bleChunk(u) {                                             // ประกอบ chunk -> ข้อความเต็ม (ลำดับขาด = ทิ้งทั้งชิ้น)
  if (!u.length) return;
  const h = u[0], fl = h & 3, sq = h >> 4;
  if (fl & 1) { BLE.buf = []; BLE.active = true; } else if (!BLE.active || sq !== BLE.exp) { BLE.active = false; return; }
  BLE.exp = (sq + 1) & 15;
  for (let i = 1; i < u.length; i++) BLE.buf.push(u[i]);
  if (fl & 2) { BLE.active = false; const b = BLE.buf; BLE.buf = []; bleMsg(b); }
}
function bleMsg(b) {
  if (!BLE.got) bleLog("ได้รับข้อมูลจากเกจแล้ว"); BLE.got++; BLE.err = "";
  if (S.link !== "on") { setLink("on"); stepMark("ble:firstMsg"); setTimeout(() => { stepMark("gps:start"); gpsKick(); }, 2500); }                 // ข้อความใดจากเกจ = ลิงก์ใช้ได้ (ไม่ต้องรอ hello)
  if (b.length === 35 && b[0] === 1) { onObj(decodeLive(b)); return; }
  if (b[0] === 123) { try { onMsg(new TextDecoder("utf-8").decode(Uint8Array.from(b))); } catch (e) {} }
}
function decodeLive(b) {                                            // เฟรมค่าสดไบนารี -> ออบเจ็กต์เดียวกับ JSON {"t":"d",...}
  const dv = new DataView(Uint8Array.from(b).buffer), u = o => dv.getUint16(o), i = o => dv.getInt16(o), f = u(27);
  const o = { t: "d", s: b[1], rpm: u(2), tps: u(4) / 10, tv: u(6) / 100, eot: i(8) / 10, bat: u(10) / 10, inj: u(12) / 100, duty: u(14) / 10, spk: i(16) / 10,
    lt: u(18) / 1000, st: u(20) / 1000, md: b[22], o2: u(23) / 1000, af: u(25) / 10,
    nt: f & 1, scs: (f >> 1) & 1, pmp: (f >> 2) & 1, bn: (f >> 3) & 1, ta: (f >> 4) & 1, sa: (f >> 5) & 1 };
  if (f & 64) o.iat = i(29) / 10;
  if (f & 128) o.map = u(31) / 10;
  if (f & 256) o.spd = u(33);
  return o;
}
function bleWrite(s) {                                              // คิวเขียนทีละคำสั่ง ; คำสั่งความเร็ว "S" ที่ค้างอยู่ถูกแทนด้วยค่าล่าสุดเสมอ
  if (!BLE.on) return false;
  if (s[0] === "S" && BLE.q.length && BLE.q[BLE.q.length - 1][0] === "S") BLE.q[BLE.q.length - 1] = s; else BLE.q.push(s);
  if (BLE.q.length > 24) BLE.q.shift();
  bleDrain(); return true;
}
async function bleDrain() {
  if (BLE.busy) return; BLE.busy = true;
  try {
    while (BLE.q.length && BLE.on) {
      const s = BL)NUIHTML"
R"NUIHTML(E.q.shift(), u = new Uint8Array(s.length);
      for (let i = 0; i < s.length; i++) u[i] = s.charCodeAt(i) & 255;
      // ส่งเป็น hex คั่นด้วยช่องว่างแบบเดียวเท่านั้น ("53 20 2d 31") — ห้ามสลับเป็นแบบติดกัน : ปลั๊กอิน Android แปลงทีละช่องด้วย Integer.parseInt
      // ถ้าติดกันยาวเกิน 8 หลัก (เช่น "S 36.0") จะโยน NumberFormatException บนเธรดของปลั๊กอินและทำให้แอปทั้งแอปปิดตัวทันที
      try { await BLE.P.writeWithoutResponse({ deviceId: BLE.id, service: BLE.svc, characteristic: BLE.rx, value: u82hex(u) }); }
      catch (e1) { BLE.err = "เขียนคำสั่งไม่สำเร็จ: " + String((e1 && (e1.message || e1)) || "").slice(0, 60); bleLog(BLE.err.slice(0, 50)); }
    }
  } catch (e) { BLE.err = "เขียนคำสั่งไม่สำเร็จ: " + String((e && (e.message || e)) || "").slice(0, 60); }
  BLE.busy = false;
}

function connect() {
  if (HOLD && !cfg.sim && transport() === "ble") { bleCleanup(); setLink("off"); BLE.err = "แอปเพิ่งหยุดทำงานตอนขั้น " + LAST_STOP + " — พักการต่ออัตโนมัติ กด “ลองใหม่” เพื่อต่ออีกครั้ง"; S.dirty = true; return; }
  clearTimeout(retryT);
  if (ws) { try { ws.onclose = ws.onerror = ws.onmessage = ws.onopen = null; ws.close(); } catch (e) {} ws = null; }
  if (cfg.sim) { bleDisconnect(); startSim(); return; }
  stopSim();
  if (transport() === "ble") { bleConnect(); return; }
  bleDisconnect();
  setLink("connecting");
  try { ws = new WebSocket("ws://" + host() + ":81/"); } catch (e) { retryT = setTimeout(connect, 1800); return; }
  ws.onmessage = e => { if (typeof e.data === "string") onMsg(e.data); };
  ws.onopen = () => { /* รอ hello */ };
  ws.onclose = ws.onerror = () => {
    if (ws) { ws.onclose = ws.onerror = null; }
    setLink("off"); S.live = null; retryT = setTimeout(connect, 1500);
  };
}
function onMsg(txt) { let o; try { o = JSON.parse(txt); } catch (e) { return; } onObj(o); }
function onObj(o) {
  switch (o.t) {
    case "hello": setLink("on"); gpsKick(); send("Q s"); break;
    case "d": S.live = o; S.liveT = nowMs(); onLive(o); break;
    case "s": S.st = o; S.dirty = true; if (window.onStatus) window.onStatus(); break;
    case "dtc": S.dtc = o; S.dirty = true; if (window.onDtc) window.onDtc(o); break;
    case "img": if (typeof lgOnReply === "function") lgOnReply(o); break;
    case "map": S.map = o; S.mapT = nowMs(); S.dirty = true; if (window.onMap) window.onMap(); break;
  }
}
/* สั่งตั้งค่าที่เกจ (เกจจำค่าไว้เอง) ; ปรับค่าในแอปทันทีให้หน้าจอไม่ค้าง */
function gset(key, val) {
  if (S.st) S.st[key] = val;
  send("P " + key + " " + Math.round(val));
  S.dirty = true;
}
function updateBanner() {
  const b = $("#banner");
  if (cfg.sim || S.link === "on") { b.classList.remove("show"); return; }
  $("#banMsg").textContent = transport() === "ble"
    ? (S.link === "connecting" ? "กำลังเชื่อมต่อเกจผ่านบลูทูธ… เปิดบลูทูธ/อนุญาตสิทธิ์ แล้วเลือก NUI-GAUGE" : "ไม่ได้เชื่อมต่อเกจ — เปิดบลูทูธ/ตำแหน่ง และให้สิทธิ์แอป แล้วกด “ลองใหม่”" + (BLE.err ? " | " + BLE.err : ""))
    : (S.link === "connecting" ? "กำลังเชื่อมต่อเกจ… ต่อ Wi-Fi ชื่อ NUI-GAUGE (รหัส 12345678) ก่อน" : "ไม่ได้เชื่อมต่อเกจ — ตรวจว่าต่อ Wi-Fi NUI-GAUGE แล้ว (ถ้ามีถามว่า 'ไม่มีอินเทอร์เน็ต' ให้เลือกคงการเชื่อมต่อไว้)");
  b.classList.add("show");
}
$("#banBtn").onclick = () => { HOLD = false; connect(); };
$("#banSim").onclick = () => { cfg.sim = true; saveCfg(); connect(); };

/* ============================================================
   โหมดจำลอง (ไม่ต้องต่อเกจ) : สร้างค่าเหมือนที่เกจส่งมา
   ============================================================ */
const AF_ROWS = (() => { const a = []; for (let r = 1000; r <= 12000; r += 500) a.push(r); return a; })(), AF_COLS = (() => { const a = []; for (let c = 0; c <= 75; c += 5) a.push(c); return a; })();
const SIM = { t0: performance.now(), rpm: 1400, st: null, dtc: null, map: null };
function simInitState() {
  SIM.st = { t: "s", rate: 18.4, err: 0, id: "K0F-A01/K0F-T01", fl: 3, veh: 1, lang: 1, bri: 200, tOn: 1, tC: 110, sOn: 1, sR: 9000, rec: 1,
    cells: 412, pts: 18652, spd: 0, demo: 1, ecuOn: 1, heap: 128000, up: 600, cl: 1, ssid: "NUI-GAUGE" };
  SIM.dtc = { t: "dtc", valid: 1, rd: 2, cl: 0, rs: 0, cur: [{ v: 2306, c: "9-2", d: "IAT HIGH" }], his: [{ v: 2050, c: "8-2", d: "TPS HIGH" }, { v: 257, c: "1-1", d: "MAP LOW" }] };
  const rows = AF_ROWS, cols = AF_COLS, NR = rows.length, NC = cols.length, AFR = [], INJ = [], IGT = [];
  for (let i = 0; i < NR; i++) { AFR[i] = []; INJ[i] = []; IGT[i] = []; const a = i / (NR - 1);
    for (let j = 0; j < NC; j++) { const b = j / (NC - 1), n = Math.sin(i * 1.7 + j * 2.3) * 0.08;
      AFR[i][j] = +(14.7 - 2.2 * b - 0.6 * a - 1.3 * a * b + n).toFixed(1); INJ[i][j] = +(0.9 + a * 5.5 + b * 3.2 + a * b * 3).toFixed(2); IGT[i][j] = +(10 + a * 22 - b * 8).toFixed(1); } }
  const flat = a => [].concat.apply([], a), skip = (i, j) => (i + j) % 7 === 0 && i > 18;
  SIM.map = { t: "map", rows, cols, cells: NR * NC, pts: 18652, rec: 1, afr: flat(AFR), inj: flat(INJ), igt: flat(IGT), n: flat(AFR.map((r, i) => r.map((v, j) => skip(i, j) ? 0 : 40))) };
}
function simLive() {
  const t = (performance.now() - SIM.t0) / 1000;
  let o;
  if (STILL) {
    o = { t: "d", s: 2, rpm: 7200, tps: 78.4 * 0.725, tv: 3.4, eot: 82, ect: 92, bat: 13.6, inj: 0.32, duty: 14, spk: 14.5, lt: 1.023, st: 1.011, md: 1, o2: 0.72, af: 13.1,
      nt: 0, scs: 1, pmp: 1, bn: 0, ta: 0, sa: 0, iat: 34, map: 92.5, spd: 128 };
    S.gps.kmh = 128; S.gps.t = nowMs(); S.gps.state = "ok";
  } else {
    let th = 0.5 + 0.5 * Math.sin(t * 0.45); th *= th;
    const target = 1400 + th * 7800 + 220 * Math.sin(t * 7) * th;
    SIM.rpm += (target - SIM.rpm) * 0.08;
    const tpsDeg = th * 72.5, locked = (t % 40) >= 28;
    o = { t: "d", s: 3, rpm: Math.round(SIM.rpm), tps: tpsDeg, tv: tpsDeg / 72.5 * 4.2, eot: 40 + 58 * (1 - Math.exp(-t / 90)), bat: 13.6 + 0.3 * Math.sin(t * 0.3),
      inj: 1.8 + th * 5, duty: 0, spk: 10 + th * 22, lt: locked ? 0.998 : 1 + 0.02 * Math.sin(t * 0.2), st: locked ? 0.998 : 1 + 0.05 * Math.sin(t * 1.7),
      md: locked ? 1 : 2 + Math.floor(t * 1.5) % 3, o2: clamp(0.45 + 0.35 * Math.sin(t * 2.3), 0, 1), af: 0, nt: (t % 40) < 6 ? 1 : 0, scs: 1, pmp: 1,
      bn: locked ? 0 : 1, ta: 0, sa: 0, iat: 31.9 + 4 * Math.sin(t * 0.2), map: 20 + tpsDeg * 1.4, spd: SIM.rpm * 0.011 };
    o.duty = o.inj * o.rpm * 0.00083333; o.af = 20 - o.o2 * 10;
    o.ect = o.eot + 10; o.sa = o.rpm >= SIM.st.sR ? 1 : 0; o.ta = o.eot >= SIM.st.tC ? 1 : 0;
    if (!cfg.gps || S.gps.state !== "ok") { S.gps.kmh = o.nt ? 0 : o.spd; S.gps.t = nowMs(); S.gps.state = "sim"; }
  }
  return o;
}
function startSim() {
  clearInterval(simTimer);
  if (!SIM.st) simInitState();
  S.st = SIM.st; S.dtc = SIM.dtc; S.map = SIM.map; S.mapT = nowMs();
  setLink("on"); updateBanner();
  simTimer = setInterval(() => { const o = simLive(); S.live = o; S.liveT = nowMs(); onLive(o); }, 80);
  S.dirty = true;
  if (window.onStatus) window.onStatus();
}
setInterval(() => { if (cfg.sim && SIM.st) { SIM.st.up++; S.dirty = true; } }, 1000);
function stopSim() { clearInterval(simTimer); simTimer = null; if (S.st === SIM.st) { S.st = {}; S.dtc = null; S.map = null; } }
function simCmd(s) {                                   // คำสั่งไปเกจ -> ตอบเองในโหมดจำลอง
  if (!SIM.st) simInitState();
  const parts = s.trim().split(/\s+/);
  if (parts[0] === "P" && parts.length >= 3) { SIM.st[parts[1]] = +parts[2]; if (parts[1] === "mc") { SIM.map.n = SIM.map.n.map(() => 0); } S.dirty = true; if (window.onStatus) window.onStatus(); }
  else if (parts[0] === "C" && parts[1] === "r") { SIM.dtc.rd = 1; setTimeout(() => { SIM.dtc.rd = 2; S.dtc = SIM.dtc; if (window.onDtc) window.onDtc(SIM.dtc); }, 700); }
  else if (parts[0] === "C" && parts[1] === "c") { SIM.dtc.cl = 1; setTimeout(() => { SIM.dtc.cl = 2; SIM.dtc.cur = []; SIM.dtc.his = []; S.dtc = SIM.dtc; if (window.onDtc) window.onDtc(SIM.dtc); }, 700); }
  else if (parts[0] === "C" && parts[1] === "e") { SIM.dtc.rs = 1; setTimeout(() => { SIM.dtc.rs = 2; if (window.onDtc) window.onDtc(SIM.dtc); }, 700); }
  else if (p)NUIHTML"
R"NUIHTML(arts[0] === "Q" && parts[1] === "d") { if (window.onDtc) window.onDtc(SIM.dtc); }
  else if (parts[0] === "Q" && parts[1] === "m") { S.map = SIM.map; if (window.onMap) window.onMap(); }
}

/* ============================================================
   GPS มือถือ -> ความเร็ว (แอปใช้ GPS นี้ ; ส่งให้เกจแสดงด้วย)
   ============================================================ */
let gpsWatch = null, gpsPrev = null;
function gpsKmhOf(c, t) {
  if (c.speed != null && !isNaN(c.speed) && c.speed >= 0) return c.speed * 3.6;
  if (gpsPrev && t > gpsPrev.t) {
    const R = 6371000, dLa = (c.latitude - gpsPrev.la) * Math.PI / 180, dLo = (c.longitude - gpsPrev.lo) * Math.PI / 180, la = c.latitude * Math.PI / 180;
    const a = Math.sin(dLa / 2) ** 2 + Math.cos(la) * Math.cos(gpsPrev.la * Math.PI / 180) * Math.sin(dLo / 2) ** 2;
    return 2 * R * Math.asin(Math.sqrt(a)) / ((t - gpsPrev.t) / 1000) * 3.6;
  }
  return null;
}
function onGpsFix(c, ts) {
  let k = gpsKmhOf(c, ts); gpsPrev = { la: c.latitude, lo: c.longitude, t: ts };
  S.gps.acc = c.accuracy != null ? c.accuracy : null;
  if (k == null || (c.accuracy && c.accuracy > 200)) return;
  if (k < 1.5) k = 0;                                  // นิ่ง: กัน GPS สั่น
  S.gps.kmh = k; S.gps.t = nowMs(); S.gps.state = "ok"; S.dirty = true;
  if (window.spdFeed) spdFeed(k / 3.6, ts || nowMs(), c.accuracy);   // หน้า "วัดความเร็ว" : รับค่าความเร็วพร้อมเวลาของ GPS
  sendSpeed();                                         // ส่งทันทีที่ได้ค่าใหม่ ไม่รอรอบถัดไป
  if (!cfg.sim && S.link === "on") send("F " + k.toFixed(2));   // พิกัดใหม่: เกจใช้จับเวลาหน้า DISTANCE
}
function gpsStop() {
  if (gpsWatch != null) {
    const C = window.Capacitor && window.Capacitor.Plugins && window.Capacitor.Plugins.Geolocation;
    try { if (C && typeof gpsWatch === "string") C.clearWatch({ id: gpsWatch }); else navigator.geolocation.clearWatch(gpsWatch); } catch (e) {}
  }
  gpsWatch = null; gpsPrev = null; S.gps.kmh = null; S.gps.state = "off"; send("S -1");
}
function gpsKick() {
  if (!cfg.gps) { gpsStop(); return; }
  if (gpsWatch != null || STILL) return;
  const C = window.Capacitor && window.Capacitor.Plugins && window.Capacitor.Plugins.Geolocation;
  if (C && C.watchPosition) {
    stepMark("gps:permission"); gpsWatch = "pending"; S.gps.state = "wait";
    C.requestPermissions().catch(() => {}).then(() => (stepMark("gps:watch"), C.watchPosition({ enableHighAccuracy: true, timeout: 15000, maximumAge: 0, interval: 1000, minimumUpdateInterval: 500 }, (p, err) => {
      if (err || !p) { S.gps.state = "wait"; return; }
      onGpsFix(p.coords, p.timestamp || Date.now());
    }))).then(id => { gpsWatch = id; }, () => { S.gps.state = "denied"; gpsWatch = null; });
    return;
  }
  if (!navigator.geolocation || !window.isSecureContext) { S.gps.state = "nosupport"; return; }
  S.gps.state = "wait";
  gpsWatch = navigator.geolocation.watchPosition(p => onGpsFix(p.coords, p.timestamp), e => { S.gps.state = e.code === 1 ? "denied" : "wait"; },
    { enableHighAccuracy: true, maximumAge: 0, timeout: 15000 });
}
function sendSpeed() {                                 // ส่งความเร็ว GPS ให้เกจ (ช่อง SPEED) ; เกจค้างค่าไว้ 6 วินาที
  if (cfg.sim || S.link !== "on") return;
  const k = gpsKmh();
  send(k != null ? "S " + k.toFixed(1) : "S -1");
}
setInterval(sendSpeed, 500);
/* ส่งสถานะดาวเทียมให้เกจ (หน้า DISTANCE) ทุก 1 วินาที : "G เจอ ใช้ cn0x10 acc" (-1 = ไม่มีข้อมูล) */
setInterval(() => {
  if (cfg.sim || S.link !== "on" || !cfg.gps) return;
  const g = S.gnss && nowMs() - S.gnss.t < 4000 ? S.gnss : null, acc = S.gps.acc != null && nowMs() - S.gps.t < 8000 ? Math.round(S.gps.acc) : -1;
  send("G " + (g ? g.vis + " " + g.used + " " + Math.round(g.cn0 * 10) : "-1 -1 0") + " " + acc);
}, 1000);
/* สถานะดาวเทียมจาก Android (GnssStatus) : window.NuiGnss.get() -> {ok,vis,used,cn0,max,s:[[cn0,used],...]} ; ไม่มี = iOS/เบราว์เซอร์ */
setInterval(() => {
  if (cfg.sim) { const n = 9 + Math.round(Math.random() * 3), u = n - 3; S.gnss = { ok: 1, vis: n + 4, used: u, cn0: 31 + Math.random() * 5, max: 42, t: nowMs(), s: Array.from({ length: n + 4 }, (_, i) => [24 + Math.random() * 20, i < u ? 1 : 0]) }; S.dirty = true; return; }
  if (!cfg.gps || !window.NuiGnss) return;
  try { const o = JSON.parse(window.NuiGnss.get()); if (o && o.ok) { o.t = nowMs(); S.gnss = o; } else S.gnss = null; S.dirty = true; } catch (e) { }
}, 1000);
/* ตัวเฝ้า GPS : ถ้าไม่มีค่าใหม่เกิน 8 วินาที (Android หยุดส่งตอนต่อ Wi-Fi ที่ไม่มีเน็ต/ประหยัดแบตเตอรี่) ให้เริ่มรับ GPS ใหม่เอง */
let gpsRestartT = 0;
setInterval(() => {
  if (!cfg.gps || cfg.sim || STILL || gpsWatch == null || gpsWatch === "pending" || document.hidden) return;
  const n = nowMs(); if (n - S.gps.t < 8000 || n - gpsRestartT < 12000) return;
  gpsRestartT = n;
  try { const C = window.Capacitor && window.Capacitor.Plugins && window.Capacitor.Plugins.Geolocation;
    if (C && typeof gpsWatch === "string") C.clearWatch({ id: gpsWatch }); else if (navigator.geolocation) navigator.geolocation.clearWatch(gpsWatch); } catch (e) {}
  gpsWatch = null; gpsPrev = null; gpsKick();
}, 3000);

/* ---------- ค้างหน้าจอ ---------- */
let wl = null;
function wakeKick() {
  if (!cfg.wake) { if (wl) { try { wl.release(); } catch (e) {} wl = null; } return; }
  try { if (navigator.wakeLock && !wl) navigator.wakeLock.request("screen").then(l => { wl = l; l.addEventListener("release", () => { wl = null; }); }).catch(() => {}); } catch (e) {}
}
document.addEventListener("visibilitychange", () => { if (!document.hidden) { wakeKick(); if (S.link !== "on" && !cfg.sim) connect(); } });

/* ============================================================
   ประวัติสำหรับกราฟ + บันทึกการไล่รถ (REC)
   ============================================================ */
let histT = 0;
function pushHist(L, now) {
  if (now - histT < 200) return; histT = now;
  S.hist.push({ t: now, rpm: L.rpm, tps: tpsPct(L), af: L.af, eot: L.eot, o2: L.o2, lt: trimPct(L.lt), st: trimPct(L.st), bat: L.bat });
  if (S.hist.length > 300) S.hist.shift();
}
const COLS = ["t", "rpm", "tps", "af", "eot", "spd", "bat", "lt", "st", "map", "spk", "inj", "bn"];   // ลำดับคอลัมน์ในแถวข้อมูลที่บันทึก
const Rec = { on: false, t0: 0, rows: [], last: 0, idle: 0, id: 0 };
function sessions() { try { return JSON.parse(LS.get("nui.sess") || "[]"); } catch (e) { return []; } }
function calcStats(rows) {
  const st = { n: rows.length, dur: rows.length ? rows[rows.length - 1][0] : 0, maxSpd: 0, maxRpm: 0, maxT: 0, avgAf: 0 };
  let afs = 0, afn = 0;
  rows.forEach(r => { if (r[5] > st.maxSpd) st.maxSpd = r[5]; if (r[1] > st.maxRpm) st.maxRpm = r[1]; if (r[4] > st.maxT) st.maxT = r[4]; if (r[3] > 5) { afs += r[3]; afn++; } });
  st.avgAf = afn ? afs / afn : 0;
  return st;
}
function recStart() {
  if (Rec.on) return;
  Rec.on = true; Rec.t0 = nowMs(); Rec.rows = []; Rec.last = 0; Rec.idle = 0;
  toast("เริ่มบันทึก (REC)"); S.dirty = true;
}
function recStop(auto) {
  if (!Rec.on) return;
  Rec.on = false;
  if (Rec.rows.length >= 5) {
    const list = sessions(), stt = calcStats(Rec.rows);
    const item = { id: Rec.t0, t0: Rec.t0, st: stt, rows: Rec.rows.map(r => r.map(v => typeof v === "number" ? +v.toFixed(2) : v)) };
    list.unshift(item);
    while (list.length > 8) list.pop();
    while (list.length && !LS.set("nui.sess", JSON.stringify(list))) list.pop();       // เต็มโควตา -> ทิ้งอันเก่า
    toast(auto ? "หยุดบันทึกอัตโนมัติ — เก็บการไล่รถแล้ว" : "หยุดบันทึก — เก็บการไล่รถแล้ว");
  } else toast("หยุดบันทึก (ข้อมูลสั้นเกินไป ไม่เก็บ)");
  S.dirty = true; if (window.onSessions) window.onSessions();
}
function recSample(L, now) {
  if (!Rec.on) return;
  if (now - Rec.last < 1000 / cfg.logHz) return;
  Rec.last = now;
  const g = gpsKmh();
  Rec.rows.push([(now - Rec.t0) / 1000, L.rpm, tpsPct(L), L.af, L.eot, g != null ? g : (isNum(L.spd) ? L.spd : 0), L.bat, trimPct(L.lt), trimPct(L.st), isNum(L.map) ? L.map : 0, L.spk, L.inj, L.bn ? 1 : 0]);
  if ((now - Rec.t0) / 1000 > )NUIHTML"
R"NUIHTML(cfg.logMax * 60) recStop(true);
}
function autoRecTick(L, now) {
  if (!cfg.autoRec) return;
  if (!Rec.on && L.rpm > 800) recStart();
  else if (Rec.on) { if (L.rpm < 300) { if (!Rec.idle) Rec.idle = now; else if (now - Rec.idle > 10000) recStop(true); } else Rec.idle = 0; }
}
function exportCsv(rows, name) {
  const csv = COLS.join(",") + "\n" + rows.map(r => r.map(v => typeof v === "number" ? +v.toFixed(3) : v).join(",")).join("\n");
  const file = name || "nui-drive.csv";
  try {
    const f = new File([csv], file, { type: "text/csv" });
    if (navigator.canShare && navigator.canShare({ files: [f] })) { navigator.share({ files: [f], title: file }).catch(() => {}); return; }
  } catch (e) {}
  try {
    const a = document.createElement("a"); a.href = URL.createObjectURL(new Blob([csv], { type: "text/csv" })); a.download = file;
    document.body.appendChild(a); a.click(); setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 500); toast("ดาวน์โหลด " + file); return;
  } catch (e) {}
  try { navigator.clipboard.writeText(csv); toast("คัดลอก CSV ไว้ในคลิปบอร์ดแล้ว"); } catch (e) { toast("ส่งออกไม่ได้บนเครื่องนี้"); }
}

/* ============================================================
   แจ้งเตือน (แบนเนอร์ + สั่น + เสียงบี๊บ)
   ============================================================ */
let actx = null;
function beep(f, ms) {
  if (!cfg.beep) return;
  try {
    actx = actx || new (window.AudioContext || window.webkitAudioContext)();
    const o = actx.createOscillator(), g = actx.createGain(); o.type = "square"; o.frequency.value = f;
    g.gain.value = 0.12; o.connect(g); g.connect(actx.destination); o.start(); o.stop(actx.currentTime + ms / 1000);
  } catch (e) {}
}
document.addEventListener("pointerdown", () => { try { actx = actx || new (window.AudioContext || window.webkitAudioContext)(); if (actx.state === "suspended") actx.resume(); } catch (e) {} }, { once: true });
const AL = { act: {}, since: {}, last: {} };
function alertCheck(L, now) {
  const st = S.st || {};
  const tpc = tpsPct(L);
  const cond = {
    temp: !!L.ta || (st.tOn === 1 && L.eot >= (st.tC || 110)),
    shift: !!L.sa,
    bounce: !!L.bn && L.rpm >= 500,
    lean: cfg.afLeanOn && tpc >= 60 && L.rpm > 3000 && L.af > cfg.afLean,
    rich: cfg.afRichOn && L.rpm > 1200 && L.af > 5 && L.af < cfg.afRich,
    batt: cfg.battOn && L.rpm > 1500 && L.bat > 1 && L.bat < cfg.battLow
  };
  const txt = {
    temp: ["เครื่องร้อน! " + Math.round(L.eot) + "°C", ""], shift: ["เปลี่ยนเกียร์!", "y"], bounce: ["ล็อกโหมดด่วน (โหมดเด้ง)", "p"],
    lean: ["ผสมบาง AF " + fx(L.af, 1), "y"], rich: ["น้ำมันหนา AF " + fx(L.af, 1), "y"], batt: ["แบตเตอรี่ต่ำ " + fx(L.bat, 1) + " V", ""]
  };
  const bar = $("#alertbar"); let html = "";
  for (const k in cond) {
    if (cond[k]) { if (!AL.since[k]) AL.since[k] = now; } else AL.since[k] = 0;
    const need = (k === "lean" || k === "rich" || k === "batt") ? 1500 : 0;       // ต้องเข้าเงื่อนไขต่อเนื่องก่อน (กันเตือนผิดตอนปล่อยคันเร่ง)
    const on = cond[k] && now - AL.since[k] >= need;
    if (on) {
      html += '<div class="alertchip ' + txt[k][1] + '">' + txt[k][0] + "</div>";
      if (!AL.act[k] || now - (AL.last[k] || 0) > 6000) {
        AL.last[k] = now;
        if (cfg.vib && navigator.vibrate) { try { navigator.vibrate([220, 90, 220]); } catch (e) {} }
        beep(k === "shift" ? 1500 : 900, 160);
      }
    }
    AL.act[k] = on;
  }
  if (bar.innerHTML !== html) { bar.innerHTML = html; bar.style.display = html ? "flex" : "none"; }
  L._alert = AL.act;
}

/* ---------- เมื่อได้ค่าสดจากเกจ ---------- */
function onLive(L) {
  const now = nowMs();
  if (L.s === 2 || L.s === 3) { pushHist(L, now); recSample(L, now); autoRecTick(L, now); alertCheck(L, now); }
  S.dirty = true;
}

/* ============================================================
   หน้าจอ : เครื่องมือกราฟ, Home, AF Map, DTC, Sensors
   ============================================================ */
const cache = {};
function put(id, txt, color) {                         // อัปเดตข้อความเฉพาะเมื่อเปลี่ยน
  const e = cache[id] || (cache[id] = { el: document.getElementById(id), t: null, c: null });
  if (!e.el) return;
  if (e.t !== txt) { e.el.textContent = txt; e.t = txt; }
  if (color !== undefined && e.c !== color) { e.el.style.color = color; e.c = color; }
}

/* ---------- กราฟเส้นบน canvas ---------- */
function prepCanvas(cv) {
  const w = cv.clientWidth, h = cv.clientHeight;
  if (!w || !h) return null;
  const k = Math.max(1, (window.devicePixelRatio || 1) * APPSCALE), bw = Math.round(w * k), bh = Math.round(h * k);
  if (cv.width !== bw || cv.height !== bh) { cv.width = bw; cv.height = bh; }
  const c = cv.getContext("2d"); c.setTransform(k, 0, 0, k, 0, 0); c.clearRect(0, 0, w, h);
  return { c, w, h };
}
/* o: {xmin,xmax,xticks:[{v,l}],axes:[{min,max,ticks:[{v,l}],color}],series:[{pts,color,ax,w}],marker:{x,color},pad:{l,r,t,b}} */
function drawChart(cv, o) {
  const P = prepCanvas(cv); if (!P) return;
  const { c, w, h } = P, ax = o.axes || [];
  const pl = (o.pad && o.pad.l) || (ax[0] ? 66 : 20), pr = (o.pad && o.pad.r) || (ax[1] ? 66 : 20), pt = (o.pad && o.pad.t) || 44, pb = 44;
  const X = v => pl + (v - o.xmin) / (o.xmax - o.xmin) * (w - pl - pr);
  const Y = (v, a) => { const A = ax[a || 0]; return h - pb - (v - A.min) / (A.max - A.min) * (h - pt - pb); };
  c.strokeStyle = "#ffffff1c"; c.lineWidth = 1; c.fillStyle = "#cfd8ea"; c.font = "600 20px system-ui,sans-serif";
  (o.xticks || []).forEach(t => { const x = X(t.v); c.beginPath(); c.moveTo(x, pt); c.lineTo(x, h - pb); c.stroke(); c.textAlign = "center"; c.fillText(t.l, x, h - 14); });
  ax.forEach((A, i) => (A.ticks || []).forEach(t => {
    const y = Y(t.v, i); if (i === 0) { c.beginPath(); c.moveTo(pl, y); c.lineTo(w - pr, y); c.stroke(); }
    c.fillStyle = A.color || "#fff"; c.font = "700 21px system-ui,sans-serif"; c.textAlign = i === 0 ? "right" : "left"; c.fillText(t.l, i === 0 ? pl - 8 : w - pr + 8, y + 7);
  }));
  c.strokeStyle = "#e6ecf8"; c.lineWidth = 1.6; c.strokeRect(pl, pt, w - pl - pr, h - pt - pb);
  c.save(); c.beginPath(); c.rect(pl, pt, w - pl - pr, h - pt - pb); c.clip();
  (o.series || []).forEach(s => {
    if (!s.pts || s.pts.length < 2) return;
    c.strokeStyle = s.color; c.lineWidth = s.w || 3.2; c.lineJoin = "round"; c.globalAlpha = s.alpha || 1; c.beginPath();
    let st = false; s.pts.forEach(p => { if (p[1] == null) { st = false; return; } const x = X(p[0]), y = Y(p[1], s.ax); if (!st) { c.moveTo(x, y); st = true; } else c.lineTo(x, y); });
    c.stroke(); c.globalAlpha = 1;
    if (s.dots) s.pts.forEach(p => { if (p[1] == null) return; c.fillStyle = s.color; c.beginPath(); c.arc(X(p[0]), Y(p[1], s.ax), 4.5, 0, 7); c.fill(); });
  });
  if (o.marker) { const x = X(o.marker.x); c.strokeStyle = o.marker.color || "#fff"; c.setLineDash([6, 6]); c.lineWidth = 2; c.beginPath(); c.moveTo(x, pt); c.lineTo(x, h - pb); c.stroke(); c.setLineDash([]); }
  c.restore();
  if (o.legend) {
    c.font = "700 22px system-ui,sans-serif"; let tw = o.legend.reduce((a, l) => a + c.measureText(l[0]).width + 62, 0), x = (w - tw) / 2;
    c.fillStyle = "#070b12"; c.strokeStyle = "#e6ecf8"; c.lineWidth = 1.4; c.beginPath(); c.roundRect ? c.roundRect(x - 14, 4, tw + 18, 34, 8) : c.rect(x - 14, 4, tw + 18, 34); c.fill(); c.stroke();
    o.legend.forEach(l => { c.fillStyle = l[1]; c.fillRect(x, 17, 26, 8); c.fillStyle = "#fff"; c.textAlign = "left"; c.fillText(l[0], x + 34, 29); x += c.measureText(l[0]).width + 62; });
  }
}
const tk = (a, b, st, f) => { const r = []; for (let v = a; v <= b + 1e-9; v += st) r.push({ v, l: f ? f(v) : String(v) }); return r; };

/* ============================================================
   HOME
   ============================================================ */
const DIAL = { cx: 200, cy: 190, a0: 150, sweep: 225 };
function dialAng(rpm) { return DIAL.a0 + DIAL.sweep * clamp(rpm, 0, cfg.rpmMax) / cfg.rpmMax; }
function polar(r, deg) { const a = deg * Math.PI / )NUIHTML"
R"NUIHTML(180; return [DIAL.cx + r * Math.cos(a), DIAL.cy + r * Math.sin(a)]; }
function arcPath(r, d0, d1) { const p0 = polar(r, d0), p1 = polar(r, d1); return "M" + p0[0].toFixed(1) + " " + p0[1].toFixed(1) + "A" + r + " " + r + " 0 " + (d1 - d0 > 180 ? 1 : 0) + " 1 " + p1[0].toFixed(1) + " " + p1[1].toFixed(1); }
function buildDial() {
  const svg = $("#dialSvg"), mid = clamp(cfg.redStart, 1000, cfg.rpmMax), am = dialAng(mid), ae = DIAL.a0 + DIAL.sweep;
  let s = '<defs><linearGradient id="gB" x1="0" y1="1" x2="1" y2="0"><stop offset="0" stop-color="#0a54e8"/><stop offset=".6" stop-color="#2da9ff"/><stop offset="1" stop-color="#9bd3ff"/></linearGradient>' +
    '<linearGradient id="gR" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#ff5a5a"/><stop offset=".5" stop-color="#ff0314"/><stop offset="1" stop-color="#c40010"/></linearGradient>' +
    '<filter id="glow" x="-30%" y="-30%" width="160%" height="160%"><feGaussianBlur stdDeviation="3.2" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>';
  s += '<path d="' + arcPath(150, DIAL.a0 - 2, ae + 2) + '" stroke="#06101f" stroke-width="34" fill="none" stroke-linecap="round"/>';
  s += '<path d="' + arcPath(150, DIAL.a0, am) + '" stroke="url(#gB)" stroke-width="26" fill="none" filter="url(#glow)"/>';
  s += '<path d="' + arcPath(142, DIAL.a0 + 1, am) + '" stroke="#d8efff" stroke-opacity=".75" stroke-width="3" fill="none"/>';
  s += '<path d="' + arcPath(150, am, ae) + '" stroke="url(#gR)" stroke-width="26" fill="none" filter="url(#glow)"/>';
  s += '<path d="' + arcPath(142, am, ae) + '" stroke="#ffb0b0" stroke-opacity=".7" stroke-width="3" fill="none"/>';
  for (let r = 0; r <= cfg.rpmMax; r += 500) {
    const maj = r % 1000 === 0, a = dialAng(r), p0 = polar(maj ? 116 : 124, a), p1 = polar(136, a);
    s += '<line x1="' + p0[0].toFixed(1) + '" y1="' + p0[1].toFixed(1) + '" x2="' + p1[0].toFixed(1) + '" y2="' + p1[1].toFixed(1) + '" stroke="#fff" stroke-width="' + (maj ? 3.4 : 1.6) + '" stroke-linecap="round"/>';
    if (r % 2000 === 0) { const q = polar(96, a); s += '<text x="' + q[0].toFixed(1) + '" y="' + (q[1] + 8).toFixed(1) + '" text-anchor="middle" font-size="25" font-weight="800" font-style="italic" fill="#fff">' + (r / 1000) + "</text>"; }
  }
  s += '<g id="dMark" style="transition:transform .06s linear"><line x1="' + (DIAL.cx + 104) + '" y1="' + DIAL.cy + '" x2="' + (DIAL.cx + 170) + '" y2="' + DIAL.cy + '" stroke="#fff" stroke-width="5" stroke-linecap="round" filter="url(#glow)"/></g>';
  svg.innerHTML = s;
}
function renderHome() {
  const L = live(), ok = !!L;
  const rpm = ok ? L.rpm : 0;
  put("hRpm", String(Math.round(rpm)));
  $("#dMark").setAttribute("transform", "rotate(" + dialAng(rpm).toFixed(1) + " " + DIAL.cx + " " + DIAL.cy + ")");
  const tp = ok ? tpsPct(L) : 0;
  $("#hWot").classList.toggle("on", ok && tp >= 75);
  const g = gpsKmh(); put("hSpd", g != null ? String(Math.round(g)) : "--");
  put("hAf", ok && L.af > 1 ? fx(L.af, 1) : "--", ok ? afColor(L.af) : "#6b7c96");
  put("hTps", ok ? fx(tp, 1) : "--");
  put("hMap", ok && isNum(L.map) ? fx(L.map, 1) : "--");
  const hot = ok && (L.ta || (S.st.tOn === 1 && L.eot >= (S.st.tC || 110)));
  put("hEot", ok ? String(Math.round(L.eot)) : "--", hot ? "#ff2a3a" : "#fff");
  const ect = ok ? (isNum(L.ect) ? L.ect : L.eot) : null;
  put("hEct", ok ? String(Math.round(ect)) : "--", hot ? "#ff2a3a" : "#fff");
  $("#tHeat").classList.toggle("flash", !!hot);
  const bn = ok && L.bn;
  put("hLt", ok ? (L.lt < 0 ? "-" : "+") + Math.abs(L.lt).toFixed(3) : "--", bn ? "#ff9a1f" : "#36f902");
  put("hSt", ok ? (L.st < 0 ? "-" : "+") + Math.abs(L.st).toFixed(3) : "--", bn ? "#ff9a1f" : "#39cdfc");
  put("hSpk", ok ? fx(L.spk, 1) : "--");
  put("hInj", ok ? String(Math.round(L.inj * 1000)) : "--");
  put("hMode", ok ? (String(L.md)) : "--", bn ? "#ff9a1f" : "#d608f7");
  $("#tMode").classList.toggle("flash", !!bn);
  // ไอคอนสถานะ
  const eo = S.link === "on" ? (ok ? { t: "ECU : Connected", c: "#2cf53a" } : { t: S.live && S.live.s === 1 ? "ECU : Connecting" : "ECU : Offline", c: "#ffd400" }) : { t: "Gauge : Offline", c: "#ff3b3b" };
  if (ok && L.s === 3) { eo.t = "ECU : Demo"; eo.c = "#d608f7"; }
  put("ecuTxt", eo.t, eo.c); $("#ecuDot").style.background = eo.c; $("#ecuDot").style.boxShadow = "0 0 10px " + eo.c;
  $("#icLink").classList.toggle("off", S.link !== "on");
  $("#icGps").classList.toggle("off", !(S.gps.state === "ok" || S.gps.state === "sim"));
}

/* ============================================================
   AF MAP
   ============================================================ */
const AFS = { tab: "table", kind: "afr", row: 6, col: 8, yaw: 0.6, auto: true };
const KIND = { afr: { n: "AF", d: 1, col: afCellColor, lo: 10, hi: 15 }, inj: { n: "INJ (ms)", d: 2, col: injCellColor, lo: 0, hi: 10 }, igt: { n: "IGT (°)", d: 1, col: igtCellColor, lo: 0, hi: 40 } };
function afDims() { const M = S.map; return [(M ? M.rows : AF_ROWS).length, (M ? M.cols : AF_COLS).length]; }
function buildAfTable() {
  const T = $("#afTable"), rows = (S.map && S.map.rows) || AF_ROWS, cols = (S.map && S.map.cols) || AF_COLS, NC = cols.length;
  T.style.gridTemplateColumns = "96px repeat(" + NC + ",minmax(84px,1fr))"; T.style.gridAutoRows = "46px";
  let h = '<div class="afh corner"><span class="a">TPS</span><span class="b">RPM</span></div>';
  cols.forEach(c => h += '<div class="afh ch">' + c.toFixed(1) + "</div>");
  rows.forEach((r, i) => { h += '<div class="afh rr">' + r + "</div>"; for (let j = 0; j < NC; j++) h += '<div class="afc empty" id="ac' + i + "_" + j + '">–</div>'; });
  T.innerHTML = h; AFS.cells = null;
}
function liveCell() {
  const L = live(); if (!L || !S.map) return null;
  const rows = S.map.rows, cols = S.map.cols, tp = L.tps;
  let bi = -1, bd = 1e9; rows.forEach((r, i) => { const d = Math.abs(r - L.rpm); if (d < bd) { bd = d; bi = i; } });
  let bj = 0; bd = 1e9; cols.forEach((c, j) => { const d = Math.abs(c - tp); if (d < bd) { bd = d; bj = j; } });
  if (L.rpm < rows[0] - 250 || L.rpm > rows[rows.length - 1] + 250) return null;
  return [bi, bj];
}
function renderAfHead() {
  const L = live(); put("afRpm", L ? String(Math.round(L.rpm)) : "0"); put("afTps", L ? fx(L.tps, 1) : "--");
}
function renderAfTable() {
  const M = S.map, K = KIND[AFS.kind]; if (!M || !M[AFS.kind]) return;
  const [NR, NC] = afDims();
  if (!AFS.cells) { AFS.cells = []; for (let i = 0; i < NR; i++) { AFS.cells[i] = []; for (let j = 0; j < NC; j++) AFS.cells[i][j] = document.getElementById("ac" + i + "_" + j); } }
  const cur = liveCell();
  for (let i = 0; i < NR; i++) for (let j = 0; j < NC; j++) {
    const e = AFS.cells[i][j]; if (!e) continue; const v = M[AFS.kind][i * NC + j], n = M.n[i * NC + j], key = n ? v + "|" + AFS.kind : "x";
    if (e._k !== key) {
      e._k = key;
      if (n) { e.className = "afc"; e.textContent = v.toFixed(K.d); e.style.setProperty("--cc", K.col(v)); } else { e.className = "afc empty"; e.textContent = "–"; e.style.removeProperty("--cc"); }
    }
    const isCur = !!cur && cur[0] === i && cur[1] === j;
    if (e._c !== isCur) { e._c = isCur; e.classList.toggle("cur", isCur); }
  }
}
function afData(i, j) { const M = S.map; const NC = M ? M.cols.length : 0; return M && M.n[i * NC + j] ? M[AFS.kind][i * NC + j] : null; }
function renderAfChart() {
  const M = S.map, cv = $("#afCv"); if (!M) return;
  const K = KIND[AFS.kind], L = live();
  const ay = AFS.kind === "afr" ? { min: 10, max: 15, ticks: tk(10, 15, 1, v => v.toFixed(0)), color: "#cfd8ea" } : { min: K.lo, max: K.hi, ticks: tk(K.lo, K.hi, (K.hi - K.lo) / 5, v => v.toFixed(0)), color: "#cfd8ea" };
  const [NR, NC] = afDims(); const pal = ["#39cdfc", "#2cf53a", "#ffe500", "#ff9a1f", "#ff2a3a", "#d608f7", "#1f86ff", "#7dffb0", "#ffd0a0", "#ff6ab0", "#a0a0ff"];
  if (AFS.tab === "3d") { draw3d(cv); return; }
  const o = { axes: [ay], series: [], pad: { l: 70, r: 24, t: 60 } };
  if (AFS.tab === "tps") {
    o.xmin =)NUIHTML"
R"NUIHTML( 0; o.xmax = 75; o.xticks = tk(0, 75, 15, v => v + "");
    for (let i = 0; i < NR; i++) { const pts = M.cols.map((c, j) => [c, afData(i, j)]); o.series.push({ pts, color: pal[i % 11], ax: 0, w: i === AFS.row ? 5 : 2, alpha: i === AFS.row ? 1 : .35, dots: i === AFS.row }); }
    if (L) o.marker = { x: clamp(L.tps, 0, 75), color: "#fff" };
  } else {
    o.xmin = M.rows[0]; o.xmax = M.rows[NR - 1]; o.xticks = M.rows.filter((r, i) => i % 2 === 0).map(r => ({ v: r, l: (r / 1000) + "k" }));
    for (let j = 0; j < NC; j++) { const pts = M.rows.map((r, i) => [r, afData(i, j)]); o.series.push({ pts, color: pal[j % 11], ax: 0, w: j === AFS.col ? 5 : 2, alpha: j === AFS.col ? 1 : .35, dots: j === AFS.col }); }
    if (L) o.marker = { x: clamp(L.rpm, o.xmin, o.xmax), color: "#fff" };
  }
  drawChart(cv, o);
}
function draw3d(cv) {
  const P = prepCanvas(cv); if (!P) return; const { c, w, h } = P, M = S.map, K = KIND[AFS.kind]; const [NR, NC] = afDims();
  const val = (i, j) => { const v = afData(i, j); return v == null ? null : v; };
  const ht = v => v == null ? 0 : (AFS.kind === "afr" ? (15 - v) / 5 : (v - K.lo) / (K.hi - K.lo)) * 7.5;
  const yaw = AFS.yaw, cy = Math.cos(yaw), sy = Math.sin(yaw), pit = 0.62, sc = Math.min(w, h * 1.5) / 16;
  const pr = (j, i, y) => { const X = (j / (NC - 1) - 0.5) * 10, Z = (i / (NR - 1) - 0.5) * 10, x = X * cy - Z * sy, z = X * sy + Z * cy; return [w / 2 + x * sc * 1.35, h * 0.52 + (z * Math.sin(pit) - y * Math.cos(pit)) * sc * 1.1, z]; };
  const quads = [];
  for (let i = 0; i < NR - 1; i++) for (let j = 0; j < NC - 1; j++) {
    const vs = [val(i, j), val(i, j + 1), val(i + 1, j + 1), val(i + 1, j)], have = vs.filter(v => v != null);
    const mv = have.length ? have.reduce((x, y) => x + y, 0) / have.length : null, hh = vs.map(v => ht(v == null ? mv : v));
    const p = [pr(j, i, hh[0]), pr(j + 1, i, hh[1]), pr(j + 1, i + 1, hh[2]), pr(j, i + 1, hh[3])];
    quads.push({ p, z: (p[0][2] + p[1][2] + p[2][2] + p[3][2]) / 4, v: have.length ? have.reduce((a, b) => a + b, 0) / have.length : null });
  }
  quads.sort((a, b) => a.z - b.z);
  c.lineJoin = "round";
  quads.forEach(q => { c.beginPath(); q.p.forEach((p, k) => k ? c.lineTo(p[0], p[1]) : c.moveTo(p[0], p[1])); c.closePath(); c.fillStyle = q.v == null ? "#0b1320" : K.col(q.v); c.fill(); c.strokeStyle = "#000a"; c.lineWidth = 1; c.stroke(); });
  const cur = liveCell(); if (cur) { const p = pr(cur[1], cur[0], ht(val(cur[0], cur[1])) + .25); c.fillStyle = "#fff"; c.beginPath(); c.arc(p[0], p[1], 9, 0, 7); c.fill(); c.strokeStyle = "#000"; c.lineWidth = 3; c.stroke(); }
  c.fillStyle = "#cfd8ea"; c.font = "600 19px system-ui"; c.textAlign = "left"; c.fillText("ลากนิ้วเพื่อหมุน  •  แกนหน้า = RPM 1000→12000 , แกนข้าง = TPS 0→75  •  สูง = " + (AFS.kind === "afr" ? "หนา (AF ต่ำ)" : "ค่าสูง"), 14, h - 12);
}
function renderAfNote() {
  const M = S.map, st = S.st || {}; if (!M) { put("afNote", "ยังไม่ได้รับตารางจากเกจ"); return; }
  const e = document.getElementById("afNote");
  const s = "ช่องที่มีข้อมูล " + (M.cells || 0) + " | ตัวอย่าง " + (M.pts || 0) + " | " + (st.rec ? "● กำลังบันทึกแมพที่เกจ" : "○ หยุดบันทึกแมพ") + " | ช่องว่าง (–) = ยังไม่มีข้อมูล";
  if (e.textContent !== s) e.textContent = s;
}
function renderAf() {
  renderAfHead(); renderAfNote();
  $("#afRecT").textContent = S.st.rec ? "REC ON" : "REC";
  if (AFS.tab === "table") renderAfTable(); else renderAfChart();
}
function setAfTab(t) {
  AFS.tab = t;
  $$("#afSide .sb").forEach(b => b.classList.toggle("on", b.dataset.af === t));
  $("#afTable").style.display = t === "table" ? "grid" : "none";
  $("#afChartBox").style.display = t === "table" ? "none" : "block";
  const pick = $("#afPick");
  if (t === "tps" || t === "rpm") {
    const M = S.map || { rows: AF_ROWS, cols: AF_COLS };
    const arr = t === "tps" ? M.rows : M.cols, sel = t === "tps" ? AFS.row : AFS.col;
    pick.innerHTML = '<span style="align-self:center;font-weight:700;margin-right:4px">' + (t === "tps" ? "RPM:" : "TPS:") + "</span>" + arr.map((v, i) => '<button class="chip' + (i === sel ? " on" : "") + '" data-i="' + i + '">' + v + "</button>").join("");
    pick.style.display = "flex";
  } else pick.style.display = "none";
  S.dirty = true; if (t !== "table") setTimeout(renderAf, 30);
}
function initAf() {
  buildAfTable();
  $$("#afSide .sb").forEach(b => b.onclick = () => setAfTab(b.dataset.af));
  $("#afPick").onclick = e => { const b = e.target.closest("button"); if (!b) return; if (AFS.tab === "tps") AFS.row = +b.dataset.i; else AFS.col = +b.dataset.i; setAfTab(AFS.tab); };
  $$("#afKind .chip").forEach(b => b.onclick = () => { AFS.kind = b.dataset.k; $$("#afKind .chip").forEach(x => x.classList.toggle("on", x === b)); if (AFS.cells) AFS.cells.forEach(r => r.forEach(e => e._k = null)); S.dirty = true; });
  $("#afRec").onclick = () => { gset("rec", S.st.rec ? 0 : 1); toast(S.st.rec ? "เริ่มบันทึกแมพที่เกจ" : "หยุดบันทึกแมพ (เกจเซฟลงหน่วยความจำ)"); };
  $("#afSave").onclick = () => { send("P ms 1"); toast("สั่งเกจเซฟแมพลงหน่วยความจำแล้ว"); };
  $("#afClr").onclick = async () => { if (await confirmBox("ล้างตารางแมพที่เกจบันทึกไว้ทั้งหมด?", "ล้างแมพ")) { gset("mc", 1); setTimeout(() => send("Q m"), 400); toast("ล้างแมพแล้ว"); } };
  let drag = null; const cv = $("#afCv");
  cv.addEventListener("pointerdown", e => { drag = { x: e.clientX, yaw: AFS.yaw }; cv.setPointerCapture(e.pointerId); });
  cv.addEventListener("pointermove", e => { if (drag && AFS.tab === "3d") { AFS.yaw = drag.yaw + (e.clientX - drag.x) / 160 / APPSCALE; S.dirty = true; } });
  cv.addEventListener("pointerup", () => { drag = null; });
  window.onMap = () => { if (S.page === "afmap") { buildAfTableIfNeeded(); } S.dirty = true; };
}
function buildAfTableIfNeeded() { /* หัวตารางใช้ค่าจากเกจ: ถ้าแกนต่างจากที่สร้างไว้ให้สร้างใหม่ */
  const M = S.map; if (!M) return; const sig = M.rows.join() + "/" + M.cols.join();
  if (AFS.sig !== sig) { AFS.sig = sig; buildAfTable(); }
}

/* ============================================================
   DTC
   ============================================================ */
const SAE = { "1-1": ["P0107", "MAP Sensor Circuit Low"], "1-2": ["P0108", "MAP Sensor Circuit High"], "7-1": ["P0117", "Engine Coolant Temp Sensor Circuit Low"], "7-2": ["P0118", "Engine Coolant Temp Sensor Circuit High"],
  "8-1": ["P0122", "Throttle Position Sensor Circuit Low"], "8-2": ["P0123", "Throttle Position Sensor Circuit High"], "9-1": ["P0112", "Intake Air Temp Sensor Circuit Low"], "9-2": ["P0113", "Intake Air Temp Sensor Circuit High"],
  "11-1": ["P0500", "Vehicle Speed Sensor"], "12-1": ["P0201", "Injector #1 Circuit"], "29-1": ["P0505", "Idle Air Control Valve (IACV)"], "33-2": ["P0605", "ECU Memory (EPROM) Error"],
  "54-1": ["54-1", "Bank Angle Sensor Low"], "57-1": ["57-1", "Over Heating"] };
function dtcInfo(d) { const m = SAE[d.c]; return m ? { code: m[0], desc: m[1], honda: d.c } : { code: d.c, desc: d.d || "UNKNOWN (see manual)", honda: d.c }; }
const DT = { tab: "dtc", last: { rd: 0, cl: 0, rs: 0 } };
function renderDtcList() {
  const D = S.dtc, al = $("#dtcAlert"), list = $("#dtcList");
  let html = "";
  if (!D || !D.valid) { al.className = "dtcalert"; $("#dtcAlertT").textContent = S.link === "on" ? (D && D.rd === 1 ? "กำลังอ่านรหัส…" : "ยังไม่ได้อ่านรหัส (กด อ่านรหัส)") : "ยังไม่ได้เชื่อมต่อเกจ"; al.firstChild.innerHTML = svgIcon("warn"); }
  else if (D.cur.length) { al.className = "dtcalert"; al.firstChild.innerHTML = svgIcon("warn"); $("#dtcAlertT").textContent = "พบรหัสความผิดปกติ " + D.cur.length + " รายการ"; }
  else { al.className = "dtcalert ok"; al.firstChild.innerHTML = svgIcon("check"); $("#dtcAlertT").textContent = "ไม่พบรหัสความผิดปกติ"; }
  if (D && D.valid) {
    D.cur.forEach(d => { const x = dtcInfo(d); html += '<div class="dtcrow"><div class="dtccode num">' + x.code + '</div><div class="dtcvl"></div><div class="dtcdesc">' + x.desc + "<small>รหัส Honda " + x.honda + "</small></div></div>"; });
    if (D.his.length) html )NUIHTML"
R"NUIHTML(+= '<div class="note" style="padding-top:10px">ประวัติรหัสที่เคยเกิด: ' + D.his.map(d => { const x = dtcInfo(d); return x.code + " (" + x.desc + ")"; }).join(" , ") + "</div>";
  }
  if (list._h !== html) { list.innerHTML = html; list._h = html; }
  const n = D && D.valid ? D.cur.length : 0, b = $("#dtcBadge"); b.style.display = n ? "block" : "none"; b.textContent = n;
}
function onDtcMsg(o) {
  const msg = { rd: ["กำลังอ่านรหัส…", "อ่านรหัสสำเร็จ", "อ่านไม่สำเร็จ (ECU ไม่ตอบ)"], cl: ["กำลังลบรหัส…", "ลบรหัสสำเร็จ", "ลบไม่สำเร็จ"], rs: ["กำลังรีเซ็ต ECU…", "รีเซ็ต ECU สำเร็จ", "รีเซ็ตไม่สำเร็จ"] };
  ["rd", "cl", "rs"].forEach(k => { if (o[k] !== DT.last[k]) { if (o[k] === 1) toast(msg[k][0]); else if (o[k] === 2 || o[k] === 3) { if (DT.last[k] === 1) toast(msg[k][o[k] - 1]); } DT.last[k] = o[k]; } });
  S.dirty = true;
}
const SENS_ROWS = [
  ["รอบเครื่อง (RPM)", L => fx(L.rpm, 0)], ["TPS (องศา ECU 0-72.5)", L => fx(L.tps, 1)], ["TPS (%)", L => fx(tpsPct(L), 1)], ["TPS (V)", L => fx(L.tv, 2)],
  ["อุณหภูมิเครื่อง ECT/EOT (°C)", L => fx(L.eot, 1)], ["แบตเตอรี่ (V)", L => fx(L.bat, 1)], ["O2 (V)", L => fx(L.o2, 2)], ["AF (อัตราส่วนผสม)", L => fx(L.af, 1)],
  ["LTFT (%)", L => sgn(trimPct(L.lt), 1)], ["STFT (%)", L => sgn(trimPct(L.st), 1)], ["หัวฉีด (ms)", L => fx(L.inj, 2)], ["หัวฉีด Duty (%)", L => fx(L.duty, 1)],
  ["จุดระเบิด (° ก่อน TDC)", L => fx(L.spk, 1)], ["MAP (kPa)", L => isNum(L.map) ? fx(L.map, 1) : "--"], ["IAT (°C)", L => isNum(L.iat) ? fx(L.iat, 1) : "--"],
  ["โหมด ECU (MMODE)", L => String(L.md)], ["เกียร์ว่าง", L => L.nt ? "ใช่" : "ไม่"], ["SCS", L => L.scs ? "ON" : "OFF"], ["ปั๊มน้ำมัน", L => L.pmp ? "ON" : "OFF"]];
function renderDtcSens() {
  const L = live(), box = $("#dtcSens");
  if (!box._b) { box._b = 1; box.innerHTML = SENS_ROWS.map((r, i) => '<div class="kv"><span>' + r[0] + '</span><b id="ds' + i + '">--</b></div>').join(""); }
  SENS_ROWS.forEach((r, i) => put("ds" + i, L ? r[1](L) : "--"));
}
function renderDtc() {
  const L = live();
  renderDtcList();
  put("rO2", L ? fx(L.o2, 2) : "--"); put("rEct", L ? fx(L.eot, 0) : "--", L && L.ta ? "#ff3b3b" : "#2cf53a");
  put("rIat", L && isNum(L.iat) ? fx(L.iat, 0) : "--"); put("rMap", L && isNum(L.map) ? fx(L.map, 1) : "--");
  put("rBat", L ? fx(L.bat, 1) : "--", L && L.bat < 11.8 ? "#ff3b3b" : "#2cf53a"); put("rPmp", L ? (L.pmp ? "ON" : "OFF") : "--");
  if (DT.tab === "sens") renderDtcSens();
  if (DT.tab === "ft") {
    const hs = S.hist, t0 = hs.length ? hs[hs.length - 1].t : 0, pts = k => hs.map(p => [(p.t - t0) / 1000, p[k]]);
    drawChart($("#ftCv"), { xmin: -60, xmax: 0, xticks: tk(-60, 0, 10, v => v + "s"), axes: [{ min: -20, max: 20, ticks: tk(-20, 20, 10, v => (v > 0 ? "+" : "") + v + "%"), color: "#cfd8ea" }], series: [{ pts: pts("lt"), color: "#36f902", ax: 0 }, { pts: pts("st"), color: "#39cdfc", ax: 0 }], pad: { l: 80, r: 24, t: 20 } });
    put("ftNow", L ? "LTFT " + sgn(trimPct(L.lt), 1) + "%   STFT " + sgn(trimPct(L.st), 1) + "%" : "--");
  }
  if (DT.tab === "o2") {
    const hs = S.hist, t0 = hs.length ? hs[hs.length - 1].t : 0, pts = (k, f) => hs.map(p => [(p.t - t0) / 1000, f ? f(p[k]) : p[k]]);
    drawChart($("#o2Cv"), { xmin: -60, xmax: 0, xticks: tk(-60, 0, 10, v => v + "s"), axes: [{ min: 0, max: 1, ticks: tk(0, 1, .25, v => v.toFixed(2)), color: "#ffe500" }, { min: 10, max: 20, ticks: tk(10, 20, 2.5, v => v.toFixed(1)), color: "#39cdfc" }],
      series: [{ pts: pts("o2"), color: "#ffe500", ax: 0 }, { pts: pts("af"), color: "#39cdfc", ax: 1 }], pad: { l: 80, r: 80, t: 20 } });
    put("o2Now", L ? "O2 " + fx(L.o2, 2) + " V   AF " + fx(L.af, 1) : "--");
  }
}
function setDtTab(t) {
  DT.tab = t; $$("#dtcSide .sb").forEach(b => b.classList.toggle("on", b.dataset.dt === t));
  ["dtc", "sens", "ft", "o2"].forEach(k => $("#dtcTab-" + k).style.display = k === t ? "flex" : "none"); S.dirty = true;
}
function initDtc() {
  $$("#dtcSide .sb").forEach(b => b.onclick = () => setDtTab(b.dataset.dt));
  $("#dtcRead").onclick = () => { if (S.link !== "on") return toast("ยังไม่ได้เชื่อมต่อเกจ"); send("C r"); setTimeout(() => send("Q d"), 600); };
  $("#dtcClear").onclick = async () => { if (S.link !== "on") return toast("ยังไม่ได้เชื่อมต่อเกจ"); if (await confirmBox("ลบรหัสความผิดปกติ (DTC) ออกจาก ECU?", "ลบ DTC")) { send("C c"); setTimeout(() => send("Q d"), 900); } };
  window.onDtc = o => { S.dtc = o; onDtcMsg(o); };
  setInterval(() => { if (S.page === "dtc" && S.link === "on" && !cfg.sim) send("Q d"); }, 1500);
  setInterval(() => { if (S.page === "afmap" && S.link === "on" && !cfg.sim) send("Q m"); }, 2500);
  setInterval(() => { if (S.link === "on" && !cfg.sim && S.page !== "dtc") send("Q d"); }, 15000);   // ให้ป้ายตัวเลข DTC ที่ปุ่มเมนูอัปเดต
}

/* ============================================================
   SENSORS (หน้าเมนู)
   ============================================================ */
const SC = [
  ["เครื่องยนต์"], ["RPM", L => fx(L.rpm, 0), "rpm", L => L.rpm / cfg.rpmMax, "#39cdfc"], ["TPS", L => fx(tpsPct(L), 1), "%", L => tpsPct(L) / 100, "#ffe500"],
  ["TPS (V)", L => fx(L.tv, 2), "V", L => L.tv / 5, "#ffe500"], ["อุณหภูมิเครื่อง", L => fx(L.eot, 0), "°C", L => L.eot / 130, L => L.eot > 110 ? "#ff3b3b" : L.eot < 60 ? "#39cdfc" : "#2cf53a"],
  ["น้ำมัน / ไอเสีย"], ["AF", L => fx(L.af, 1), "", L => (20 - L.af) / 10, L => afColor(L.af)], ["O2", L => fx(L.o2, 2), "V", L => L.o2, "#ffe500"],
  ["LTFT", L => sgn(trimPct(L.lt), 1), "%", L => (trimPct(L.lt) + 25) / 50, "#36f902"], ["STFT", L => sgn(trimPct(L.st), 1), "%", L => (trimPct(L.st) + 25) / 50, "#39cdfc"],
  ["หัวฉีด", L => fx(L.inj, 2), "ms", L => L.inj / 10, "#fb6737"], ["Duty หัวฉีด", L => fx(L.duty, 1), "%", L => L.duty / 100, "#fb6737"],
  ["จุดระเบิด", L => fx(L.spk, 1), "°", L => L.spk / 45, "#ffdd01"], ["MAP", L => isNum(L.map) ? fx(L.map, 1) : "--", "kPa", L => (L.map || 0) / 110, "#37dbff"],
  ["ไฟ / อื่น ๆ"], ["แบตเตอรี่", L => fx(L.bat, 1), "V", L => (L.bat - 8) / 8, L => L.bat < 11.8 || L.bat > 15 ? "#ff3b3b" : "#2cf53a"], ["IAT", L => isNum(L.iat) ? fx(L.iat, 0) : "--", "°C", L => (L.iat || 0) / 80, "#39cdfc"],
  ["ความเร็ว (GPS)", () => { const g = gpsKmh(); return g != null ? String(Math.round(g)) : "--"; }, "km/h", () => (gpsKmh() || 0) / 200, "#fff"],
  ["ปั๊มน้ำมัน", L => L.pmp ? "ON" : "OFF", "", L => L.pmp ? 1 : 0, "#2cf53a"], ["เกียร์ว่าง", L => L.nt ? "ว่าง" : "ติดเกียร์", "", L => L.nt ? 1 : 0, "#ffd400"],
  ["SCS", L => L.scs ? "ON" : "OFF", "", L => L.scs ? 1 : 0, "#2cf53a"], ["โหมด ECU", L => L.bn || L.md > 1 ? "เด้ง M" + L.md : "M" + L.md, "", L => L.md / 4, L => L.bn ? "#ff9a1f" : "#d608f7"]];
let sensBuilt = false;
function renderSensors() {
  const g = $("#sGrid");
  if (!sensBuilt) {
    sensBuilt = true;
    g.innerHTML = SC.map((c, i) => c.length === 1 ? '<div class="shead">' + c[0] + "</div>" : '<div class="scard"><div class="k">' + c[0] + '</div><div class="v num"><span id="sv' + i + '">--</span><small>' + c[2] + '</small></div><div class="bar"><i id="sb' + i + '"></i></div></div>').join("") +
      '<div class="box sinfo"><div class="kv"><span>รหัส ECU</span><b id="siId">--</b></div><div class="kv"><span>จำนวนแฟลช ECU</span><b id="siFl">--</b></div><div class="kv"><span>อัตราอ่าน ECU</span><b id="siRt">--</b></div><div class="kv"><span>ข้อผิดพลาดการอ่าน</span><b id="siEr">--</b></div></div>';
  }
  const L = live(), st = S.st || {};
  SC.forEach((c, i) => {
    if (c.length === 1) return;
    const col = L ? (typeof c[4] === "function" ? c[4](L) : c[4]) : "#5c6b82";
    put("sv" + i, L ? c[1](L) : "--", col);
    const b = document.getElementById("sb" + i); if (b) { const w = L ? clamp(c[3](L), 0, 1) * 100 : 0; b.style.width = w.toFixed(0) + "%"; b.style.background = col; }
  });
  put("siId", st.id || "--"); put("siFl", st.fl >= 0 ? String(st.fl) : "--"); put("siRt", st.rate != null ? fx(st.rate, 1) + " Hz" : "--"); put("siEr", st.err != null ? String(st.err) : "--");
}

/* ============================================================
   วัดความเร)NUIHTML"
R"NUIHTML(็ว GPS : จับเวลา + ความเร็ว ที่ระยะ 100/200/210/300/420/500/560/600/700/800/880/1000 เมตร
   - ระยะ = อินทิเกรตความเร็ว GPS (ค่าโดปเปลอร์) ตามเวลาของ GPS ; จุดตัดระยะคำนวณแทรกค่าให้ ไม่ปัดตามรอบ 1 วินาทีของ GPS
   - หน่วยความเร็ว: km/h · m/s (เมตรต่อวินาที) · ft/s (ฟุตต่อวินาที) · mph   หน่วยระยะ: เมตร / ฟุต
   - โหมด: ออกตัวจากหยุดนิ่ง (เริ่มจับเวลาเองเมื่อรถขยับ) / เริ่มทันที (เริ่มจับตั้งแต่กดปุ่ม ใช้วัดช่วงที่รถวิ่งอยู่แล้ว)
   ============================================================ */
const SP_T = [100, 200, 210, 300, 420, 500, 560, 600, 700, 800, 880, 1000];                 // เมตร
const SP_FT = 3.28084;
const SP_UNITS = { kmh: ["km/h", 3.6], ms: ["m/s", 1], fts: ["ft/s", SP_FT], mph: ["mph", 2.23694] };
const SP = { st: "idle", t0: 0, d: 0, lastT: 0, lastV: 0, wall: 0, v: 0, hasFix: false, splits: [], still: 0 };

function spHist() { try { return JSON.parse(LS.get("nui.spd") || "[]"); } catch (e) { return []; } }
function spSave() {
  if (!SP.splits.length) return;
  const h = spHist(); h.unshift({ ts: Date.now(), md: cfg.spMd, sp: SP.splits.map(x => ({ d: x.d, t: +x.t.toFixed(3), v: +x.v.toFixed(2) })) });
  h.length = Math.min(h.length, 30);
  while (h.length && !LS.set("nui.spd", JSON.stringify(h))) h.pop();
}
function spReset() { Object.assign(SP, { st: "idle", t0: 0, d: 0, lastT: 0, lastV: 0, splits: [], still: 0 }); S.dirty = true; }

function spdFeed(v, ts) {                                          // v = m/s , ts = เวลา GPS (ms)
  SP.v = v; SP.wall = nowMs(); SP.hasFix = true;
  if (SP.st === "armed") {
    if (v < 1) { SP.lastT = ts; SP.lastV = 0; return; }              // ยังไม่ขยับ (< 3.6 km/h)
    const prev = SP.lastT && ts - SP.lastT < 3000 ? SP.lastT : ts - 500;
    SP.t0 = (prev + ts) / 2;                                          // สมมุติว่าเร่งเชิงเส้นจากหยุดนิ่ง: เริ่มออกตัวกึ่งกลางระหว่างสองจุด
    SP.d = v * (ts - SP.t0) / 2000; SP.lastT = ts; SP.lastV = v; SP.st = "run"; S.dirty = true;
    spCross(0, SP.d, SP.t0, ts, 0, v);
    return;
  }
  if (SP.st !== "run") return;
  const dt = (ts - SP.lastT) / 1000; if (dt <= 0) return;
  const seg = (SP.lastV + v) / 2 * dt;
  spCross(SP.d, SP.d + seg, SP.lastT, ts, SP.lastV, v);
  SP.d += seg; SP.lastT = ts; SP.lastV = v; S.dirty = true;
  if (SP.splits.length >= SP_T.length) { SP.st = "done"; spSave(); toast("วัดครบ " + SP_T[SP_T.length - 1] + " เมตรแล้ว"); }
}
function spCross(d0, d1, t0, t1, v0, v1) {                          // บันทึกทุกระยะเป้าหมายที่คร่อมอยู่ใน (d0, d1]
  for (const T of SP_T) {
    if (SP.splits.some(x => x.d === T) || !(T > d0 && T <= d1)) continue;
    const f = (T - d0) / (d1 - d0);
    SP.splits.push({ d: T, t: (t0 + f * (t1 - t0) - SP.t0) / 1000, v: v0 + (v1 - v0) * f });
  }
}
function spPress() {
  if (SP.st === "armed" || SP.st === "run") { if (SP.st === "run") spSave(); SP.st = "idle"; toast("หยุดวัดแล้ว"); S.dirty = true; return; }
  if (gpsKmh() == null && !cfg.sim) { toast("ยังไม่มีสัญญาณ GPS — เปิดแอปกลางแจ้งแล้วรอสักครู่"); return; }
  spReset();
  if (cfg.spMd === "roll") {
    SP.t0 = Date.now(); SP.lastT = SP.t0; SP.lastV = (gpsKmh() || 0) / 3.6; SP.st = "run"; SP.wall = nowMs(); toast("เริ่มจับเวลาแล้ว");
  } else { SP.st = "armed"; toast("พร้อมแล้ว — ออกตัวได้เลย"); }
  S.dirty = true;
}
function spConv() { return SP_UNITS[cfg.spU] || SP_UNITS.kmh; }
const spFmtD = m => cfg.spDU === "ft" ? Math.round(m * SP_FT) + " ft" : Math.round(m) + " m";
const spFmtD2 = m => cfg.spDU === "ft" ? Math.round(m) + " m" : Math.round(m * SP_FT) + " ft";

function initSpeed() {
  const bind = (id, attr, key) => $("#" + id).addEventListener("click", e => {
    const b = e.target.closest(".chip"); if (!b) return; cfg[key] = b.dataset[attr]; saveCfg(); S.dirty = true;
  });
  bind("spUnit", "u", "spU"); bind("spDU", "du", "spDU"); bind("spMode", "md", "spMd");
  $("#spGo").onclick = spPress; $("#spRst").onclick = () => { spReset(); toast("รีเซ็ตแล้ว"); };
  setInterval(() => { if (S.gps.state === "sim" && S.gps.kmh != null) spdFeed(S.gps.kmh / 3.6, nowMs()); }, 200);   // โหมดจำลอง
}
/* ---------- สถานะดาวเทียม : จำนวนที่ใช้/เจอ + ความแรงสัญญาณ ----------
   Android: อ่านจาก GnssStatus ผ่าน window.NuiGnss (MainActivity) ได้จำนวนดาวเทียมและ C/N0 (dB-Hz) จริง
   iOS / เบราว์เซอร์: ระบบไม่ให้ข้อมูลดาวเทียม -> ประเมินความแรงจากความแม่นยำ GPS (accuracy, เมตร) แทน */
function gnssBars(g, acc) {                                    // 0..5
  if (g && g.ok && g.used > 0) return Math.max(1, Math.min(5, Math.round((g.cn0 - 15) / 5)));
  if (acc != null) return acc <= 5 ? 5 : acc <= 10 ? 4 : acc <= 20 ? 3 : acc <= 50 ? 2 : 1;
  return 0;
}
function gnssCard() {
  const g = S.gnss && nowMs() - S.gnss.t < 4000 ? S.gnss : null, fix = gpsKmh() != null || S.gps.state === "sim";
  const acc = S.gps.acc != null && nowMs() - S.gps.t < 8000 ? S.gps.acc : null;
  let st, cls;
  const bars0 = gnssBars(g, fix ? acc : null);
  if (fix && g && g.ok && g.used > 0) S.gnssPeak = Math.max(S.gnssPeak || 0, g.cn0); else if (!fix && nowMs() - (S.gps.t || 0) > 5000) S.gnssPeak = 0;   // ค่าแรงสุดค้างไว้ตั้งแต่ล็อกได้
  if (S.gps.state === "denied") { st = "ไม่ได้รับอนุญาตใช้ตำแหน่ง"; cls = "bad"; }
  else if (S.gps.state === "nosupport") { st = "เครื่องนี้ไม่รองรับ GPS"; cls = "bad"; }
  else if (fix) { st = bars0 >= 4 ? "พร้อมวัด · ล็อกสัญญาณแล้ว" : "ล็อกแล้ว · รอสัญญาณแรงขึ้น"; cls = bars0 >= 4 ? "ok" : "wait"; }
  else if (g && g.vis > 0) { st = "กำลังล็อกสัญญาณ… เจอ " + g.vis + " ดวง"; cls = "wait"; }
  else { st = "กำลังค้นหาดาวเทียม…"; cls = "wait"; }
  const b = gnssBars(g, fix ? acc : null);
  const cn = g && g.ok && g.used > 0 ? g.cn0 : null;
  const lbl = !b ? "--" : b >= 5 ? "ดีมาก" : b === 4 ? "ดี" : b === 3 ? "พอใช้" : b === 2 ? "อ่อน" : "อ่อนมาก";
  let h = '<div class="gh ' + cls + '"><i></i><b>' + st + "</b></div>";
  if (g && g.ok) h += '<div class="gr"><span>ดาวเทียมที่ใช้ <b>' + g.used + "</b> / เจอ <b>" + g.vis + "</b> ดวง</span>" + (acc != null && fix ? "<span>±" + Math.round(acc) + " m</span>" : "") + "</div>";
  else h += '<div class="gr"><span>จำนวนดาวเทียม: ' + (S.gps.state === "sim" ? "จำลอง" : "ดูได้เฉพาะแอป Android") + "</span>" + (acc != null && fix ? "<span>±" + Math.round(acc) + " m</span>" : "") + "</div>";
  h += '<div class="gb"><span class="sig">';
  for (let i = 1; i <= 5; i++) h += '<u class="' + (i <= b ? "on" : "") + '" style="height:' + (5 + i * 3) + 'px"></u>';
  h += "</span><span>ความแรงสัญญาณ: <b>" + lbl + "</b>" + (cn != null ? " · " + cn.toFixed(0) + " dB-Hz (แรงสุด " + (S.gnssPeak || cn).toFixed(0) + ")" : "") + "</span></div>";
  if (g && g.ok && g.s && g.s.length) {                         // แท่งความแรงของแต่ละดวง (สีเข้ม = ใช้คำนวณตำแหน่ง)
    h += '<div class="gs">' + g.s.slice(0, 20).map(x => '<u class="' + (x[1] ? "use" : "") + '" style="height:' + Math.max(3, Math.min(30, Math.round(x[0] * 0.7))) + 'px"></u>').join("") + "</div>";
  }
  return h;
}
function renderSpeed() {
  const [uName, uK] = spConv();
  $$("#spUnit .chip").forEach(b => b.classList.toggle("on", b.dataset.u === cfg.spU));
  $$("#spDU .chip").forEach(b => b.classList.toggle("on", b.dataset.du === cfg.spDU));
  $$("#spMode .chip").forEach(b => b.classList.toggle("on", b.dataset.md === cfg.spMd));
  const g = gpsKmh(), run = SP.st === "run", ex = run ? (nowMs() - SP.wall) / 1000 : 0;
  const v = run ? SP.v : (g != null ? g / 3.6 : null);
  $("#spV").textContent = v == null ? "--" : (v * uK).toFixed(uK > 3 || uK === 1 ? 0 : 1).replace(/^(\d+)$/, "$1");
  $("#spU").textContent = uName;
  const d = run || SP.st === "done" ? SP.d + (run ? SP.v * Math.min(ex, 1.5) : 0) : 0;
  const el = run ? (SP.lastT - SP.t0) / 1000 + Math.min(ex, 1.5) : SP.st === "done" && SP.splits.length ? SP.splits[SP.splits.length - 1].t : 0;
  $("#spD").textContent = cfg.spDU === "ft" ? Math.round(d * SP_FT) + " ft" : Math.round(d) + " m";
  $("#spT").textContent = el.toFixed(2) + " s";
  $("#spSt").textContent = (SP.st === "armed" ? "พร้อม — รอออกตัว… " : run ? "กำลังวัด… " : SP.st === "done" ? ")NUIHTML"
R"NUIHTML(เสร็จสิ้น " : "หยุด ") +
    "· GPS: " + (g != null ? "ok" : S.gps.state === "denied" ? "ไม่ได้รับอนุญาต" : "รอสัญญาณ");
  $("#spGo").textContent = SP.st === "armed" || run ? "หยุด" : "เริ่มวัด";
  $("#spGo").className = "btn " + (SP.st === "armed" || run ? "red" : "grn");
  let h = '<div class="hd"><span>ระยะ</span><span>เวลา</span><span>ความเร็ว (' + uName + ')</span></div>';
  const nxt = SP_T.find(T => !SP.splits.some(x => x.d === T));
  for (const T of SP_T) {
    const x = SP.splits.find(y => y.d === T);
    h += '<div class="rw' + (x ? " ok" : T === nxt && (run || SP.st === "armed") ? " cur" : "") + '"><span class="a">' + spFmtD(T) + "<small>" + spFmtD2(T) + "</small></span>" +
      '<span class="t">' + (x ? x.t.toFixed(2) + " s" : "--") + '</span><span class="v">' + (x ? (x.v * uK).toFixed(uK === 1 || uK > 3 ? (uK === 1 ? 1 : 0) : 1) : "--") + "</span></div>";
  }
  const tb = $("#spTbl"); if (tb._h !== h) { tb.innerHTML = h; tb._h = h; }
  { const gh = gnssCard(), gb = $("#spGps"); if (gb._h !== gh) { gb.innerHTML = gh; gb._h = gh; } }
  const best = {}; spHist().forEach(r => r.sp.forEach(x => { if (!best[x.d] || x.t < best[x.d].t) best[x.d] = x; }));
  let hh = "<h5>ดีที่สุดที่เคยทำได้</h5>" + (Object.keys(best).length ? SP_T.filter(T => best[T]).map(T => spFmtD(T) + " " + best[T].t.toFixed(2) + " s").join(" · ") : "ยังไม่มีประวัติ");
  const hb = $("#spHist"); if (hb._h !== hh) { hb.innerHTML = hh; hb._h = hh; }
}

/* ============================================================
   หน้าต่างเลือกเกจบลูทูธในแอป : สแกน BLE แล้วแสดงรายการ -> แตะ "เชื่อมต่อ" ได้เลย
   ไม่ต้องจับคู่ในตั้งค่ามือถือ ไม่ใช้รหัส PIN (ช่อง GATT ของเกจไม่ได้ตั้งให้เข้ารหัส)
   ============================================================ */
const BP = { on: false, devs: {}, all: false, lsn: null, timer: null, scanning: false };
// อุปกรณ์ที่จับคู่ไว้ในเครื่อง (Android เท่านั้น) : เห็นเกจได้แม้เกจไม่ได้โฆษณา เพราะกำลังต่อกับระบบมือถือ (HID) อยู่
async function bleBondedList(P) {
  try { const r = await P.getBondedDevices(); return Array.isArray(r) ? r : (r && r.devices) || []; } catch (e) { return []; }
}
async function bleBondedGauge(P) {
  const l = (await bleBondedList(P)).filter(d => /^NUI/i.test(d.name || ""));
  return l.length ? l[0].deviceId : "";
}
const bpIsGauge = d => /^NUI/i.test(d.name || "") || (d.uuids || []).some(u => String(u).toLowerCase() === BLE.svc);
function bpRender() {
  const arr = Object.values(BP.devs).filter(d => BP.all || bpIsGauge(d)).sort((a, b) => (bpIsGauge(b) - bpIsGauge(a)) || ((b.rssi || -999) - (a.rssi || -999)));
  const el = $("#bpList");
  let h = "";
  for (const d of arr) {
    const nm = String(d.name || "(ไม่มีชื่อ)").replace(/[<>&]/g, "");
    h += '<div class="dv' + (bpIsGauge(d) ? " gauge" : "") + '"><div class="n">' + nm + "<small>" + String(d.id).replace(/[<>&]/g, "") + '</small></div><span class="rs">' + (d.rssi != null ? d.rssi + " dBm" : d.bonded ? "จับคู่ไว้" : "") +
      '</span><button class="btn sm grn" data-pk="' + String(d.id).replace(/"/g, "") + '">เชื่อมต่อ</button></div>';
  }
  if (!arr.length) h = '<div class="empty">' + (BP.err ? "⚠ " + BP.err.replace(/[<>&]/g, "") : BP.scanning ? "กำลังค้นหา NUI-GAUGE…<br>เช็กว่าเกจเปิดอยู่ และเปิดบลูทูธ + ตำแหน่ง (Location) ของมือถือแล้ว" : "ไม่พบเกจ — กด “สแกนใหม่” หรือ “แสดงทุกอุปกรณ์”") + "</div>";
  if (el._h !== h) { el.innerHTML = h; el._h = h; }
  $("#bpSt").textContent = BP.scanning ? "กำลังสแกน…" : "หยุดสแกนแล้ว";
  $("#bpAll").textContent = BP.all ? "เฉพาะเกจ" : "แสดงทุกอุปกรณ์";
}
async function bpStop() {
  clearTimeout(BP.timer); BP.scanning = false;
  const P = BLE.P; if (BP.lsn) { try { BP.lsn.remove(); } catch (e) {} BP.lsn = null; }
  if (P) { try { await P.stopLEScan(); } catch (e) {} }
}
async function bpScan() {
  const P = blePlugin(); BP.err = ""; BP.devs = {}; bpRender();
  if (!P) { BP.err = "บลูทูธใช้ได้เฉพาะในแอปมือถือ"; bpRender(); return; }
  await bpStop();
  try {
    await P.initialize({ androidNeverForLocation: false });
    BP.lsn = await P.addListener("onScanResult", r => {
      const dv = r && r.device; if (!dv || !dv.deviceId) return;
      BP.devs[dv.deviceId] = { id: dv.deviceId, name: dv.name || r.localName || "", rssi: r.rssi, uuids: r.uuids || [] };
      bpRender();
    });
    for (const d of await bleBondedList(P)) if (!BP.devs[d.deviceId]) BP.devs[d.deviceId] = { id: d.deviceId, name: d.name || "", rssi: null, uuids: [], bonded: true };
    BP.scanning = true; bpRender();
    await P.requestLEScan({ allowDuplicates: true, scanMode: 2 });
    BP.timer = setTimeout(() => { bpStop().then(bpRender); }, 30000);
  } catch (e) {
    BP.scanning = false; BP.err = String((e && (e.message || e)) || "สแกนไม่สำเร็จ").slice(0, 120) + " — ตรวจสิทธิ์ “อุปกรณ์ใกล้เคียง/ตำแหน่ง” และเปิดบลูทูธ";
    bleLog("สแกนพลาด: " + BP.err.slice(0, 60)); bpRender();
  }
}
function blePick() {
  BP.on = true; BP.all = false; $("#blePk").classList.add("show"); bpScan();
}
async function bpClose() { BP.on = false; $("#blePk").classList.remove("show"); await bpStop(); }
$("#bpClose").onclick = bpClose;
$("#bpScan").onclick = bpScan;
$("#bpAll").onclick = () => { BP.all = !BP.all; bpRender(); };
$("#bpList").addEventListener("click", async e => {
  const b = e.target.closest("[data-pk]"); if (!b) return;
  cfg.bleId = b.dataset.pk; saveCfg(); await bpClose(); bleLog("เลือกเกจแล้ว"); connect();
});

/* ============================================================
   โปรไฟล์บลูทูธ (HID) : จับคู่เกจกับมือถือ -> ขึ้นในตั้งค่า > บลูทูธ ของเครื่อง และต่อกลับเองเมื่อเปิดบลูทูธ
   แอปยังต่อเกจผ่านช่อง GATT เดิมได้ตามปกติ (ลิงก์เดียวกัน) ; Android เท่านั้นที่มี createBond / isBonded
   ============================================================ */
async function bleCheckBond() {
  const P = BLE.P, id = BLE.id || cfg.bleId; if (!P || !id) return;
  try { const r = await P.isBonded({ deviceId: id }); BLE.bonded = !!(r && r.isBonded); } catch (e) { BLE.bonded = null; }
  S.dirty = true;
}
async function bleBondNow() {
  const P = blePlugin(), id = BLE.id || cfg.bleId;
  if (!P || !id) { toast("ต้องเชื่อมต่อเกจในแอปก่อน แล้วค่อยกดจับคู่", 4000); return; }
  if (BLE.bonding) return;
  BLE.bonding = true; S.dirty = true;
  try {
    await bleCheckBond();
    if (BLE.bonded) { toast("จับคู่กับเกจไว้แล้ว", 3000); return; }
    toast("กำลังจับคู่… ถ้ามีหน้าต่างถามให้กด “จับคู่” (ไม่ต้องใส่รหัส)", 7000);
    bleLog("เริ่มจับคู่กับเกจ");
    await P.createBond({ deviceId: id });
    await bleCheckBond();
    bleLog("จับคู่สำเร็จ"); toast("จับคู่สำเร็จ — เกจขึ้นในตั้งค่า > บลูทูธ ของมือถือแล้ว", 5000);
  } catch (e) {
    const m = String((e && (e.message || e)) || "").slice(0, 80);
    bleLog("จับคู่พลาด: " + m.slice(0, 40));
    toast("จับคู่ไม่สำเร็จ" + (m ? ": " + m : "") + " — ลอง “ลืมการจับคู่” ที่เกจ + ลืมอุปกรณ์ NUI-GAUGE ในตั้งค่าบลูทูธมือถือ แล้วจับคู่ใหม่", 8000);
  } finally { BLE.bonding = false; S.dirty = true; }
}

/* ============================================================
   ภาพหน้าบูตของเกจ : เลือกรูปในมือถือ -> แอปแปลงเป็น "โค้ด C" ความละเอียดเต็มจอ 320x240 (RGB565)
   -> ดาวน์โหลด/คัดลอกเป็นไฟล์ splash_custom.h -> วางไว้ที่ include/ แล้ว Build เฟิร์มแวร์
   (ไม่ส่งภาพผ่านบลูทูธอีกแล้ว : ภาพไม่แตก ไม่ค้าง และได้เต็มความละเอียดจอ)
   รูปแบบโค้ดเหมือน tools/img2splash.py : ปัดสีเป็น RGB565 แบบใกล้สุด + Floyd-Steinberg แบบ serpentine
   ============================================================ */
const LG = { W: 320, H: 240, fit: "cover", dither: true, name: "", url: "", code: "", vals: null, src: null, msg: "", wait: null, busy: false };
const LG_FILE = "splash_custom.h";

/* ย่อรูปทีละครึ่ง (คมกว่าย่อทีเดียวมาก ๆ) แล้วคืน canvas ขนาด tw x th */
function lgScale(src, tw, th) {
  let cur = src, cw = src.naturalWidth || src.width, ch = src.naturalHeight || src.height;
  tw = Math.max(1, Math.round(tw)); th = Math.max(1, Math.round(th));
  while (cw >= tw * 2 || ch >= th * 2) {
    const nw = cw >= tw * 2 ? Math.max(tw, cw >> 1) : cw, nh = ch >= th * 2 ? Ma)NUIHTML"
R"NUIHTML(th.max(th, ch >> 1) : ch;
    const t = document.createElement("canvas"); t.width = nw; t.height = nh;
    const x = t.getContext("2d"); x.imageSmoothingEnabled = true; x.imageSmoothingQuality = "high"; x.drawImage(cur, 0, 0, nw, nh);
    cur = t; cw = nw; ch = nh;
  }
  if (cw === tw && ch === th && cur !== src) return cur;
  const o = document.createElement("canvas"); o.width = tw; o.height = th;
  const c = o.getContext("2d"); c.imageSmoothingEnabled = true; c.imageSmoothingQuality = "high"; c.drawImage(cur, 0, 0, tw, th);
  return o;
}

/* RGBA (W*H*4) -> RGB565 (Uint16Array) : ปัดเศษใกล้สุด + Floyd-Steinberg serpentine (dither=false = ไม่กระจายสี เหมาะโลโก้สีเรียบ) */
function lgTo565(rgba, W, H, dither) {
  const a = new Float32Array(W * H * 3), out = new Uint16Array(W * H), mx = [31, 63, 31], q = [0, 0, 0];
  for (let i = 0; i < W * H; i++) { a[i * 3] = rgba[i * 4]; a[i * 3 + 1] = rgba[i * 4 + 1]; a[i * 3 + 2] = rgba[i * 4 + 2]; }
  for (let y = 0; y < H; y++) {
    const rev = dither && (y & 1), d = rev ? -1 : 1;
    for (let k = 0; k < W; k++) {
      const x = rev ? W - 1 - k : k, p = (y * W + x) * 3;
      for (let c = 0; c < 3; c++) {
        const old = a[p + c]; let v = Math.round(old / 255 * mx[c]); v = v < 0 ? 0 : v > mx[c] ? mx[c] : v; q[c] = v;
        if (dither) {
          const err = old - v / mx[c] * 255, xn = x + d, xb = x - d;
          if (xn >= 0 && xn < W) a[p + d * 3 + c] += err * 7 / 16;
          if (y + 1 < H) {
            const pn = p + W * 3;
            if (xb >= 0 && xb < W) a[pn - d * 3 + c] += err * 3 / 16;
            a[pn + c] += err * 5 / 16;
            if (xn >= 0 && xn < W) a[pn + d * 3 + c] += err * 1 / 16;
          }
        }
      }
      out[y * W + x] = (q[0] << 11) | (q[1] << 5) | q[2];
    }
  }
  return out;
}

/* ข้อความโค้ด C (ไฟล์ splash_custom.h) */
function lgToCode(vals, W, H, name) {
  const hx = v => "0x" + (v + 0x10000).toString(16).slice(1).toUpperCase();
  const L = ["#pragma once", "#include <Arduino.h>", "",
    "// ภาพหน้าบูต/รีบูตที่ตั้งเอง RGB565 " + W + "x" + H + " (เต็มความละเอียดจอ) — สร้างจากแอป จากรูป: " + String(name || "").replace(/[^\w.\- ]/g, "_"),
    "// วางไฟล์นี้ไว้ที่ include/" + LG_FILE + " แล้ว Build เฟิร์มแวร์ใหม่ (เฟิร์มแวร์จะใช้ภาพนี้แทนภาพมาตรฐานอัตโนมัติ)",
    "#define SPLASH_CUSTOM_W " + W, "#define SPLASH_CUSTOM_H " + H, "",
    "// เก็บใน flash (PROGMEM) ใช้ tft.pushImage() โดยเปิด setSwapBytes(true)",
    "static const uint16_t SPLASH_CUSTOM[SPLASH_CUSTOM_W * SPLASH_CUSTOM_H] PROGMEM = {"];
  for (let i = 0; i < vals.length; i += 16) {
    const r = []; for (let j = i; j < i + 16 && j < vals.length; j++) r.push(hx(vals[j]));
    L.push("  " + r.join(",") + ",");
  }
  L.push("};", "");
  return L.join("\n");
}

function lgBuild() {                                         // วาดรูปลง 320x240 -> แปลง RGB565 -> สร้างโค้ด + ภาพตัวอย่าง
  if (!LG.src) return;
  const iw = LG.src.naturalWidth || LG.src.width, ih = LG.src.naturalHeight || LG.src.height;
  const k = LG.fit === "cover" ? Math.max(LG.W / iw, LG.H / ih) : LG.fit === "stretch" ? 0 : Math.min(LG.W / iw, LG.H / ih);
  const dw = k ? iw * k : LG.W, dh = k ? ih * k : LG.H;
  const c = document.createElement("canvas"); c.width = LG.W; c.height = LG.H;
  const x = c.getContext("2d"); x.fillStyle = "#000"; x.fillRect(0, 0, LG.W, LG.H);
  const sc = lgScale(LG.src, dw, dh);
  x.imageSmoothingEnabled = false; x.drawImage(sc, Math.round((LG.W - sc.width) / 2), Math.round((LG.H - sc.height) / 2));
  const vals = lgTo565(x.getImageData(0, 0, LG.W, LG.H).data, LG.W, LG.H, LG.dither);
  LG.vals = vals; LG.code = lgToCode(vals, LG.W, LG.H, LG.name);
  const pc = document.createElement("canvas"); pc.width = LG.W; pc.height = LG.H;                  // ตัวอย่าง = ผลหลังแปลงเป็น RGB565 จริง
  const px = pc.getContext("2d"), im = px.createImageData(LG.W, LG.H);
  for (let i = 0; i < vals.length; i++) {
    const v = vals[i], r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
    im.data[i * 4] = (r << 3) | (r >> 2); im.data[i * 4 + 1] = (g << 2) | (g >> 4); im.data[i * 4 + 2] = (b << 3) | (b >> 2); im.data[i * 4 + 3] = 255;
  }
  px.putImageData(im, 0, 0); LG.url = pc.toDataURL("image/png");
}
function lgPicked(file) {
  if (!file) return;
  const img = new Image(), u = URL.createObjectURL(file);
  img.onload = () => {
    LG.src = img; LG.name = file.name; LG.msg = "";
    try { lgBuild(); } catch (e) { LG.src = null; LG.code = ""; LG.url = ""; LG.msg = "✗ แปลงรูปไม่สำเร็จ (รูปใหญ่เกินหน่วยความจำมือถือ?) ลองย่อรูปให้เล็กลงก่อน"; }
    URL.revokeObjectURL(u); lgRefresh();
  };
  img.onerror = () => { LG.src = null; LG.code = ""; LG.url = ""; LG.msg = "✗ เปิดรูปนี้ไม่ได้ — ใช้ไฟล์ PNG หรือ JPG"; URL.revokeObjectURL(u); lgRefresh(); };
  img.src = u;
}
function lgRefresh() { const b = $("#setOpts"); if (b) b._h = null; if (typeof setSub !== "undefined" && setSub === "logo") renderSetSub(); S.dirty = true; }

function lgDownload() {                                      // ดาวน์โหลด/แชร์ไฟล์ splash_custom.h
  if (!LG.code) return;
  try {
    const f = new File([LG.code], LG_FILE, { type: "text/plain" });
    if (navigator.canShare && navigator.canShare({ files: [f] })) { navigator.share({ files: [f], title: LG_FILE }).catch(() => {}); return; }
  } catch (e) {}
  try {
    const a = document.createElement("a"); a.href = URL.createObjectURL(new Blob([LG.code], { type: "text/plain" })); a.download = LG_FILE;
    document.body.appendChild(a); a.click(); setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 800); toast("ดาวน์โหลด " + LG_FILE, 3000); return;
  } catch (e) {}
  lgCopy();
}
async function lgCopy() {                                    // คัดลอกโค้ดทั้งหมดไปวางเองได้
  if (!LG.code) return;
  try { await navigator.clipboard.writeText(LG.code); toast("คัดลอกโค้ดแล้ว — วางลงไฟล์ include/" + LG_FILE, 4000); return; } catch (e) {}
  try {
    const t = document.createElement("textarea"); t.value = LG.code; t.style.cssText = "position:fixed;left:-9999px;top:0";
    document.body.appendChild(t); t.select(); const ok = document.execCommand("copy"); t.remove();
    toast(ok ? "คัดลอกโค้ดแล้ว — วางลงไฟล์ include/" + LG_FILE : "คัดลอกไม่ได้ ใช้ปุ่มดาวน์โหลดแทน", 4000);
  } catch (e) { toast("คัดลอกไม่ได้ ใช้ปุ่มดาวน์โหลดแทน", 4000); }
}

/* ---- ลบโลโก้เก่าที่เคยส่งผ่านบลูทูธ (เฟิร์มแวร์รุ่น 1.3.x) ---- */
function lgWaitReply(ev, ms) { return new Promise(res => { const t = setTimeout(() => { LG.wait = null; res(null); }, ms); LG.wait = { ev, done: o => { clearTimeout(t); LG.wait = null; res(o); } }; }); }
function lgOnReply(o) { if (LG.wait && LG.wait.ev === o.ev) LG.wait.done(o); }   // เรียกจาก onObj case "img"
async function lgDelete() {
  if (LG.busy) return;
  if (S.link !== "on" || transport() !== "ble") { toast("ต้องเชื่อมต่อเกจทางบลูทูธก่อน"); return; }
  if (!(await confirmBox("ลบโลโก้เก่าที่เคยส่งผ่านบลูทูธออกจากเกจ?", "ลบ"))) return;
  LG.busy = true; send("I d"); const r = await lgWaitReply("d", 4000); LG.busy = false;
  LG.msg = r && r.ok ? "ลบแล้ว — เกจจะใช้ภาพที่ฝังในเฟิร์มแวร์ตอนบูตครั้งต่อไป" : "เกจไม่ตอบ"; lgRefresh();
}

function logoHtml() {
  const st = S.st || {}, has = st.spl, kb = LG.code ? Math.round(LG.code.length / 1024) : 0;
  let h = '<div class="box">' + okv("เฟิร์มแวร์เกจ", st.fw || "--") + (has ? okv("โลโก้เก่าที่ส่งทางบลูทูธ", '<span class="hl">ยังค้างอยู่ในเกจ</span>') : "") + "</div>";
  h += oh("รูปหน้าบูต", LG.src ? LG.name : "ยังไม่ได้เลือกรูป", obtn("logopick", "เลือกรูป"));
  if (LG.url) {
    h += '<div style="padding:8px;text-align:center"><img src="' + LG.url + '" style="width:320px;max-width:100%;aspect-ratio:4/3;image-rendering:pixelated;border:1px solid #1e8bff;border-radius:6px;background:#000"><div class="note">ตัวอย่างความละเอียดจริง 320×240 (หลังแปลงเป็นสี RGB565 ที่จอเกจแสดงได้)</div></div>';
    h += oh("การจัดภาพ", "", oseg("lgfit", [["cover", "เต็มจอ (ครอป)"], ["contain", "เห็นทั้งภาพ"], ["stretch", "ยืดเต็ม"]], LG.fit));
    h += oh("กระจายสี (dither)", "เปิด)NUIHTML"
R"NUIHTML( = ภาพไล่เฉดเนียน ปิด = โลโก้สีเรียบคมกว่า", osw("lgdith", LG.dither));
    h += '<div style="padding:8px">' + obtn("logodl", "ดาวน์โหลดไฟล์ " + LG_FILE + " (" + kb + " KB)", "grn") + "</div>";
    h += '<div style="padding:0 8px 8px">' + obtn("logocopy", "หรือ คัดลอกโค้ดทั้งหมด") + "</div>";
    h += '<div class="note"><b>ขั้นต่อไป :</b><br>1) วางไฟล์ <b>' + LG_FILE + '</b> ไว้ในโฟลเดอร์ <b>include/</b> ของโปรเจกต์ (อัปโหลดขึ้น GitHub ทับของเดิมได้เลย)<br>2) Build เฟิร์มแวร์ใหม่ (GitHub → Actions → Build Firmware)<br>3) อัปเดตเฟิร์มแวร์เข้าเกจ (ตั้งค่า → เฟิร์มแวร์เกจ / OTA) — เกจจะใช้ภาพนี้ตอนบูตทันที ไม่ต้องตั้งค่าอื่น</div>';
  }
  if (LG.msg) h += '<div class="note ' + (/^✓/.test(LG.msg) ? "good" : /^✗/.test(LG.msg) ? "bad" : "") + '">' + LG.msg.replace(/[<>&]/g, "") + "</div>";
  if (has) h += oh("ลบโลโก้เก่าในเกจ", "เป็นภาพที่เคยส่งทางบลูทูธ (รุ่นเก่า) — ถ้าไม่ลบ เกจจะใช้ภาพเก่าก่อนภาพที่ฝังในเฟิร์มแวร์", obtn("logodel", "ลบ"));
  h += '<div class="note"><b>วิธีเตรียมรูป :</b> ใช้รูปแนวนอนสัดส่วน 4:3 (เช่น 640×480 หรือ 960×720) PNG/JPG ยิ่งคมยิ่งดี — แอปย่อเป็น 320×240 เต็มจอให้เอง ตัวหนังสือควรหนาและอยู่ห่างขอบ ~5% รายละเอียดดูไฟล์ docs/วิธีเปลี่ยนโลโก้หน้าบูต.md</div>';
  return h;
}

/* ============================================================
   ไล่รถ (Drive log) + วิเคราะห์อาการ, ตั้งค่า, การนำทาง, เริ่มระบบ
   ============================================================ */
const DV = { tab: "run", viewId: null, sel: { rpm: 1, tps: 1, af: 1, spd: 1, eot: 0, lt: 0, st: 0, bat: 0, map: 0, spk: 0 }, sumT: 0 };
function demoRows() {                                   // ตัวอย่าง 40 วินาที (ใช้ตอนโหมดจำลองและยังไม่เคยบันทึก)
  const rows = [];
  for (let i = 0; i <= 200; i++) {
    const t = i * 0.2, k = t / 40;
    const rpm = 3800 + 5600 * Math.sin(Math.min(1, k * 1.9) * Math.PI / 2) * (k < .55 ? 1 : 1 - (k - .55) * .9) + 120 * Math.sin(t * 5);
    const tps = clamp(40 + 55 * Math.sin(k * Math.PI * 1.1) + 6 * Math.sin(t * 1.3), 20, 98);
    const af = 13.0 + 0.5 * Math.sin(t * .8) + 0.25 * Math.sin(t * 9) - (k < .1 ? 2 * (1 - k * 10) : 0);
    rows.push([t, rpm, tps, af, 70 + 26 * k, 40 + 143 * Math.sin(k * Math.PI * .85), 13.6, 2.3, 1.1, 60, 15, 3, 0]);
  }
  return rows;
}
function driveView() {                                  // {rows, running, title}
  if (Rec.on) return { rows: Rec.rows, running: true };
  const ss = sessions();
  if (DV.viewId) { const x = ss.find(s => s.id === DV.viewId); if (x) return { rows: x.rows, running: false, sess: x }; }
  if (ss.length) return { rows: ss[0].rows, running: false, sess: ss[0] };
  if (cfg.sim) { if (!DV._demo) DV._demo = demoRows(); return { rows: DV._demo, running: false, demo: true }; }
  return { rows: [], running: false };
}
function renderDrive() {
  const V = driveView(), rows = V.rows, st = calcStats(rows);
  $("#recPill").className = "recPill " + (Rec.on ? "on" : "idle");
  if (DV.tab === "run") {
    put("dMaxSpd", rows.length ? String(Math.round(st.maxSpd)) : "--"); put("dMaxRpm", rows.length ? Math.round(st.maxRpm).toLocaleString("en-US") : "--");
    put("dAvgAf", st.avgAf ? fx(st.avgAf, 1) : "--"); put("dMaxT", rows.length ? String(Math.round(st.maxT)) : "--");
    const dur = st.dur, xmax = Math.max(40, Math.ceil(Math.min(dur, 1e5) / 10) * 10), win = Math.min(xmax, 120), xmin = xmax > 120 ? xmax - 120 : 0;
    const rmax = Math.max(10000, Math.ceil(st.maxRpm / 2000) * 2000);
    const pts = f => rows.map(r => [r[0], f(r)]);
    drawChart($("#drvCv"), { xmin, xmax: xmin + win, xticks: tk(xmin, xmin + win, win > 60 ? 20 : 10, v => v + "s"),
      axes: [{ min: 0, max: rmax, ticks: tk(0, rmax, 2000, v => v === 0 ? "0" : v / 1000 + "k"), color: "#ff2a3a" }, { min: 0, max: 100, ticks: tk(0, 100, 20), color: "#ffe500" }],
      series: [{ pts: pts(r => r[1]), color: "#ff1a1a", ax: 0 }, { pts: pts(r => r[2]), color: "#ffe500", ax: 1 }, { pts: pts(r => r[3] * 3), color: "#1e9bff", ax: 1, w: 2.6 }],
      legend: [["RPM", "#ff1a1a"], ["AF", "#1e9bff"], ["TPS", "#ffe500"]] });
  } else if (DV.tab === "graph") renderDrvGraph(rows);
  else if (DV.tab === "sum" && nowMs() - DV.sumT > 1500) { DV.sumT = nowMs(); renderSummary(V); }
}
const GS = [["rpm", "RPM", "#ff1a1a", 1, r => r[1], 0, () => Math.max(10000, cfg.rpmMax * .8)], ["tps", "TPS", "#ffe500", 1, r => r[2], 0, () => 100], ["af", "AF", "#1e9bff", 1, r => r[3], 8, () => 20],
  ["spd", "ความเร็ว", "#ffffff", 1, r => r[5], 0, () => 200], ["eot", "อุณหภูมิ", "#ff7a00", 1, r => r[4], 0, () => 130], ["lt", "LTFT", "#36f902", 1, r => r[7], -25, () => 25],
  ["st", "STFT", "#39cdfc", 1, r => r[8], -25, () => 25], ["bat", "แบต", "#d608f7", 1, r => r[6], 8, () => 16], ["map", "MAP", "#37dbff", 1, r => r[9], 0, () => 110], ["spk", "จุดระเบิด", "#ffdd01", 1, r => r[10], 0, () => 45]];
function buildGTgl() {
  $("#gTgl").innerHTML = GS.map(g => '<button class="chip' + (DV.sel[g[0]] ? " on" : "") + '" data-g="' + g[0] + '" style="flex:0 0 auto;padding:0 12px;min-width:0;border-color:' + g[2] + '">' + g[1] + "</button>").join("");
}
function renderDrvGraph(rows) {
  const st = calcStats(rows), xmax = Math.max(40, Math.ceil(st.dur / 10) * 10), xmin = xmax > 300 ? xmax - 300 : 0;
  const series = GS.filter(g => DV.sel[g[0]]).map(g => ({ pts: rows.map(r => [r[0], (g[4](r) - g[5]) / (g[6]() - g[5]) * 100]), color: g[2], ax: 0, w: 2.8 }));
  drawChart($("#drvCv2"), { xmin, xmax, xticks: tk(xmin, xmax, (xmax - xmin) > 100 ? 60 : 10, v => v + "s"), axes: [{ min: 0, max: 100, ticks: tk(0, 100, 25, v => v + "%"), color: "#cfd8ea" }], series, pad: { l: 70, r: 24, t: 64 } });
}
function sev(level, title, text) { return '<div class="sumcard ' + level + '"><div class="dot"></div><div><h5>' + title + "</h5><p>" + text + "</p></div></div>"; }
function analyze(rows) {
  const out = [], st = S.st || {}, avg = (a, f) => a.length ? a.reduce((s, r) => s + f(r), 0) / a.length : null, sd = (a, f) => { if (a.length < 3) return 0; const m = avg(a, f); return Math.sqrt(avg(a, r => (f(r) - m) ** 2)); };
  const valid = rows.filter(r => r[3] > 5);
  if (rows.length < 20) return [sev("info", "ข้อมูลยังน้อย", "ต้องมีข้อมูลอย่างน้อยประมาณ 10 วินาทีขึ้นไป — กด REC ที่แท็บ \"ไล่รถ\" แล้วขับหรือเร่งเครื่องตามปกติ จากนั้นกด หยุด")];
  const wot = valid.filter(r => r[2] >= 70 && r[1] > 3000), cru = valid.filter(r => r[2] >= 5 && r[2] <= 35 && r[1] >= 2000 && r[1] <= 6000), idl = valid.filter(r => r[1] >= 900 && r[1] <= 2200 && r[2] < 6);
  if (wot.length >= 3) { const a = avg(wot, r => r[3]); out.push(a > 13.8 ? sev("bad", "เปิดคันเร่งมาก: ผสมบาง (AF " + a.toFixed(1) + ")", "ช่วงคันเร่ง ≥70% ผสมบางกว่าเป้าหมาย 12.2–13.2 เสี่ยงร้อน/น็อค/กำลังตก ควรเติมน้ำมันที่ช่วงรอบนี้ หรือตรวจรั่วอากาศ/หัวฉีด/ปั๊ม") :
    a < 11.5 ? sev("warn", "เปิดคันเร่งมาก: ผสมหนา (AF " + a.toFixed(1) + ")", "น้ำมันหนาเกินไป เปลืองและอาจทำให้รอบแรงไม่ไป/หัวเทียนดำ ลองลดน้ำมันช่วงนี้") : sev("ok", "เปิดคันเร่งมาก: AF " + a.toFixed(1) + " ปกติ", "อยู่ในช่วงที่เหมาะกับการเร่งเต็ม (ประมาณ 11.5–13.8)")); }
  else out.push(sev("info", "ยังไม่มีช่วงเร่งเต็ม", "ไม่พบข้อมูลช่วงคันเร่ง ≥70% และรอบ >3000 — ลองเร่งช่วงที่ปลอดภัยแล้วบันทึกใหม่"));
  if (cru.length >= 5) { const a = avg(cru, r => r[3]); out.push(a > 16 ? sev("bad", "ช่วงเดินทาง: บางเกิน (AF " + a.toFixed(1) + ")", "อาจมีอาการสะอึก/เร่งไม่ขึ้น/ร้อน — เช็กรั่วอากาศ ท่อไอดี และค่าน้ำมันช่วงคันเร่งน้อย") : a < 13.2 ? sev("warn", "ช่วงเดินทาง: หนา (AF " + a.toFixed(1) + ")", "ช่วงคันเร่งน้อยหนากว่าปกติ อาจเปลืองน้ำมัน") : sev("ok", "ช่วงเดินทาง: AF " + a.toFixed(1) + " ปกติ", "ผสมอยู่ในช่วงประหยัด/ลื่น (ประมาณ 13.2–16)")); }
  if (idl.length >= 5) { const s = sd(idl, r => r[3]); out.push(s > 1.2 ? sev("warn", "รอบเดินเบา: AF แกว่ง (±" + s.toFixed(1) + ")", "เดินเบาไม่นิ่ง/สะดุด — ตรวจหัวเทียน หัวฉีด รั่วอากาศ และสายเซ็นเซอร์ O2") : sev("ok", "รอบเดินเบา: นิ่งดี", "AF แกว่งเพียง ±" + s.toFixed(1))); }
  const lt = avg(rows, r => Math.abs(r[7])), sts = sd(rows, r => r[8]);
  out.push(lt > 8 ? sev("bad", "ค่าชดเชยระยะยาว (LTFT) สูง: เฉลี่ย ±" + lt.toFixed(1) + ")NUIHTML"
R"NUIHTML(%", "ECU ต้องชดเชยมาก แปลว่าการจ่ายน้ำมัน/อากาศผิดจากแมพ — ตรวจรั่วอากาศ หัวฉีดตัน ปั๊มอ่อน หรือรีเซ็ตค่าเรียนรู้") : lt > 4 ? sev("warn", "LTFT ค่อนข้างสูง ±" + lt.toFixed(1) + "%", "เริ่มชดเชยมากกว่าปกติ ควรติดตามต่อ") : sev("ok", "ค่าชดเชย (LTFT) ปกติ", "เฉลี่ย ±" + lt.toFixed(1) + "%"));
  if (sts > 6) out.push(sev("warn", "STFT แกว่งมาก (σ " + sts.toFixed(1) + "%)", "ค่าชดเชยระยะสั้นแกว่ง อาจเป็นเซ็นเซอร์ O2 เริ่มเสื่อม/โหมดเด้ง (ยังไม่ล็อกโหมด)"));
  const bn = rows.filter(r => r[12]).length; if (bn > rows.length * .2) out.push(sev("warn", "โหมดเด้ง " + Math.round(bn / rows.length * 100) + "% ของเวลา", "ECU ยังไม่ล็อกโหมด — ควรล็อกโหมดด่วนก่อนไล่รถเพื่อให้ผลแม่นยำ"));
  const mt = Math.max.apply(null, rows.map(r => r[4])), lim = st.tC || 110;
  out.push(mt >= lim ? sev("bad", "อุณหภูมิสูงสุด " + mt.toFixed(0) + "°C (เกินที่ตั้งเตือน " + lim + "°C)", "เครื่องร้อน — ตรวจน้ำหล่อเย็น/น้ำมันเครื่อง พัดลม และอย่าเร่งต่อเนื่อง") : mt >= lim - 12 ? sev("warn", "อุณหภูมิสูงสุด " + mt.toFixed(0) + "°C ใกล้ค่าเตือน", "ควรระวังการเร่งหนักต่อเนื่อง") : sev("ok", "อุณหภูมิสูงสุด " + mt.toFixed(0) + "°C ปกติ", "ต่ำกว่าค่าเตือน " + lim + "°C"));
  const mr = Math.max.apply(null, rows.map(r => r[1])), sr = st.sR || 9000, over = rows.filter(r => r[1] >= sr).length;
  if (over) out.push(sev("info", "รอบเกินจุดเปลี่ยนเกียร์ " + over + " ตัวอย่าง", "รอบสูงสุด " + Math.round(mr).toLocaleString("en-US") + " rpm (ตั้งเตือนไว้ที่ " + sr + ")"));
  const bmin = Math.min.apply(null, rows.map(r => r[6]).filter(v => v > 1)); if (isFinite(bmin) && bmin < cfg.battLow) out.push(sev("warn", "แบตเตอรี่ต่ำสุด " + bmin.toFixed(1) + " V", "แรงดันต่ำขณะวิ่ง ตรวจชุดชาร์จ/แบตเตอรี่"));
  if (S.dtc && S.dtc.valid && S.dtc.cur.length) out.push(sev("bad", "พบ DTC " + S.dtc.cur.length + " รายการ", S.dtc.cur.map(d => { const x = dtcInfo(d); return x.code + " " + x.desc; }).join(" , ") + " — ดูที่หน้า DTC"));
  return out;
}
function renderSummary(V) {
  const ss = sessions(); let h = analyze(V.rows).join("");
  h += '<div class="sessions"><h5>การไล่รถที่บันทึกไว้' + (V.demo ? " (กำลังแสดงข้อมูลตัวอย่างจากโหมดจำลอง)" : "") + "</h5>" + (ss.length ? ss.map(s => '<div class="srow"><div class="grow"><b>' + new Date(s.t0).toLocaleString("th-TH", { dateStyle: "short", timeStyle: "short" }) + "</b> — " + fmtDur(s.st.dur) + " นาที<small>เร็วสุด " + Math.round(s.st.maxSpd) + " km/h • " + Math.round(s.st.maxRpm) + " rpm • AF เฉลี่ย " + fx(s.st.avgAf, 1) + " • " + Math.round(s.st.maxT) + "°C</small></div>" +
    '<button class="btn sm" data-sopen="' + s.id + '">ดู</button><button class="btn sm ghost" data-scsv="' + s.id + '">CSV</button><button class="btn sm red" data-sdel="' + s.id + '">ลบ</button></div>').join("") : '<div class="note">ยังไม่มีข้อมูล — กด REC ที่แท็บ "ไล่รถ"</div>') + "</div>";
  $("#sumWrap").innerHTML = h;
}
function setDvTab(t) {
  DV.tab = t; $$("#drvTabs .tabb").forEach(b => b.classList.toggle("on", b.dataset.dv === t));
  ["run", "graph", "sum"].forEach(k => $("#dv-" + k).classList.toggle("on", k === t)); DV.sumT = 0; S.dirty = true;
}
function initDrive() {
  $$("#drvTabs .tabb").forEach(b => b.onclick = () => setDvTab(b.dataset.dv));
  $("#recPill").onclick = () => { if (Rec.on) return; if (S.link !== "on" && !cfg.sim) toast("ยังไม่ได้เชื่อมต่อเกจ — จะบันทึกเมื่อมีข้อมูล"); recStart(); };
  $("#recStop").onclick = () => { if (Rec.on) recStop(); else toast("ยังไม่ได้เริ่มบันทึก (กด REC)"); };
  buildGTgl();
  $("#gTgl").onclick = e => { const b = e.target.closest("button"); if (!b) return; DV.sel[b.dataset.g] = DV.sel[b.dataset.g] ? 0 : 1; b.classList.toggle("on"); S.dirty = true; };
  $("#sumWrap").onclick = async e => {
    const b = e.target.closest("button"); if (!b) return; const ss = sessions();
    if (b.dataset.sopen) { DV.viewId = +b.dataset.sopen; DV.sumT = 0; toast("แสดงการไล่รถที่เลือก"); setDvTab("run"); }
    else if (b.dataset.scsv) { const s = ss.find(x => x.id === +b.dataset.scsv); if (s) exportCsv(s.rows, "nui-drive-" + s.id + ".csv"); }
    else if (b.dataset.sdel && await confirmBox("ลบการไล่รถนี้?", "ลบ")) { LS.set("nui.sess", JSON.stringify(ss.filter(x => x.id !== +b.dataset.sdel))); if (DV.viewId === +b.dataset.sdel) DV.viewId = null; DV.sumT = 0; S.dirty = true; }
  };
  window.onSessions = () => { DV.sumT = 0; DV.viewId = null; S.dirty = true; };
}

/* ============================================================
   เฟิร์มแวร์เกจ / อัปเดต OTA : ตรวจรุ่นจอในไฟล์ .bin ก่อนส่ง (เกจตรวจซ้ำอีกชั้นก่อนเขียน)
   ============================================================ */
const FW_SLOT = 0x1F0000;
const FW = { info: null, buf: null, name: "", size: 0, tag: null, err: "", force: false, busy: false, up: 0, res: null };
function fwRefresh() { const b = $("#setOpts"); if (b) b._h = null; if (S.page === "settings" && setSub === "fw") renderSetSub(); S.dirty = true; }
function fwLoadInfo() {
  if (cfg.sim || transport() === "ble") { FW.info = null; return; }       // โหมดบลูทูธ: อ่านข้อมูลจากสถานะที่เกจส่งมา (ไม่ผ่าน HTTP)
  fetch("http://" + host() + "/info", { cache: "no-store" }).then(r => r.json()).then(j => { FW.info = j; fwRefresh(); }).catch(() => {});
}
function fwParse(u8) {                                     // ตรวจหัวไฟล์ + หาป้ายรุ่น (ต้องตรงกับที่เกจตรวจ)
  const r = { tag: null, err: "" };
  if (u8.length < 64) { r.err = "ไฟล์เล็กผิดปกติ"; return r; }
  if (u8[0] !== 0xE9 || u8[32] !== 0x32 || u8[33] !== 0x54 || u8[34] !== 0xCD || u8[35] !== 0xAB) { r.err = "ไม่ใช่ไฟล์เฟิร์มแวร์แอป — ใช้ firmware.bin (ห้ามใช้ merged.bin หรือ bootloader.bin)"; return r; }
  if ((u8[12] | (u8[13] << 8)) !== 0) { r.err = "ไฟล์นี้สร้างสำหรับชิปอื่น (ไม่ใช่ ESP32)"; return r; }
  if (u8.length > FW_SLOT) { r.err = "ไฟล์ใหญ่เกินช่อง OTA (" + Math.round(u8.length / 1024) + " KB)"; return r; }
  const P = [64, 64, 78, 85, 73, 70, 87, 64, 64];            // ตัวอักษรของหัวป้าย (เก็บเป็นตัวเลข ไม่ให้ซ้ำกับป้ายจริงในไฟล์เกจ)
  for (let i = 0; i + 9 < u8.length; i++) {
    if (u8[i] !== 64) continue;
    let k = 0; while (k < 9 && u8[i + k] === P[k]) k++;
    if (k < 9) continue;
    let t = "", j = i + 9;
    while (j < u8.length && t.length < 110) { t += String.fromCharCode(u8[j]); if (t.length >= 2 && t.slice(-2) === String.fromCharCode(64, 64)) break; j++; }
    if (t.slice(-2) !== String.fromCharCode(64, 64) || t.indexOf("env=") < 0 || t.indexOf("chip=") < 0) continue;
    const g = key => { const m = t.match(new RegExp(key + "=([^;@]+)")); return m ? m[1] : ""; };
    r.tag = { env: g("env"), lcd: g("lcd"), chip: g("chip"), ver: g("ver") };
    return r;
  }
  r.err = "ไม่พบป้ายรุ่นในไฟล์ — เป็นเฟิร์มแวร์รุ่นเก่า (ก่อนมีระบบ OTA) หรือไม่ใช่ไฟล์ของโปรเจกต์นี้";
  return r;
}
function fwPicked(file) {
  if (!file) return;
  const rd = new FileReader();
  rd.onload = () => {
    const buf = rd.result, r = fwParse(new Uint8Array(buf));
    Object.assign(FW, { buf, name: file.name, size: file.size, tag: r.tag, err: r.err, force: false, res: null, up: 0 });
    fwRefresh();
  };
  rd.onerror = () => { FW.err = "อ่านไฟล์ไม่ได้"; FW.tag = null; fwRefresh(); };
  rd.readAsArrayBuffer(file);
}
function fwVerdict() {                                      // -> {k:"none|ok|diff|bad", txt}
  const st = S.st || {};
  if (!FW.buf) return { k: "none", txt: "" };
  if (FW.err || !FW.tag) return { k: "bad", txt: FW.err || "ไฟล์ใช้ไม่ได้" };
  if (!st.env) return { k: "bad", txt: "ยังไม่ทราบรุ่นของเกจ — ต่อ Wi-Fi เกจก่อน" };
  if (FW.tag.chip && st.brd && FW.tag.chip !== "ESP32") return { k: "bad", txt: "ชิปไม่ตรง" };
  if (FW.tag.env === st.env) return { k: "ok", txt: "ตรงกับเกจ: จอ " + st.lcd + " (" + st.env + ")" };
  return { k: "diff", txt: "ไฟล์นี้สำหรับจอ " + FW.tag.lcd + " (" + FW.tag.env + ") แต่เกจใช้จอ " + (st.lcd || "?") + " (" + st.env + ") — ถ้าอัปเดตแล้วจออาจเพี้ยน/ขาว" };
}
function fwUpload() {
  const x = new XMLHttpRequest(), fd = new FormData();
  FW.busy = true; FW.up = 0; FW.res = null; fwRefresh();
  x.open("POST", "http://" + host() + "/update?force=" + (FW.force ?)NUIHTML"
R"NUIHTML( 1 : 0));
  x.upload.onprogress = e => { if (e.lengthComputable) { FW.up = Math.round(e.loaded * 100 / e.total); fwRefresh(); } };
  x.onload = () => {
    FW.busy = false;
    try { FW.res = JSON.parse(x.responseText); } catch (e) { FW.res = { ok: 0, msg: "เกจตอบกลับไม่ถูกต้อง" }; }
    if (FW.res.ok) { FW.buf = null; toast("อัปเดตสำเร็จ — เกจกำลังรีสตาร์ต", 4000); }
    fwRefresh();
  };
  x.onerror = x.ontimeout = () => { FW.busy = false; FW.res = { ok: 0, msg: "ส่งไฟล์ไม่สำเร็จ — ตรวจว่ายังต่อ Wi-Fi เกจอยู่ (เกจยังใช้เฟิร์มแวร์เดิม)" }; fwRefresh(); };
  x.timeout = 180000;
  fd.append("fw", new Blob([FW.buf], { type: "application/octet-stream" }), FW.name);
  x.send(fd);
}
function fwHtml() {
  const st = S.st || {}, I = FW.info, v = fwVerdict();
  let h = '<div class="box">' + okv("รุ่นบอร์ด", st.brd || "--") + okv("ไดร์เวอร์จอที่เกจใช้อยู่", st.lcd ? '<span class="hl">' + st.lcd + "</span>" : "--") +
    okv("ชื่อรุ่นไฟล์ (env)", st.env ? '<span class="hl">' + st.env + "</span>" : "--") + okv("เวอร์ชันเฟิร์มแวร์", st.fw || "--");
  if (I) h += okv("ชิป", I.chip + " · " + I.cores + " คอร์ · " + I.mhz + " MHz · แฟลช " + Math.round(I.flashKB / 1024) + " MB") + okv("ช่องที่รันอยู่", I.slot + " (" + I.appKB + " / " + I.slotKB + " KB)") + okv("Build", I.build) + okv("MAC", I.mac);
  h += "</div>";
  h += '<div class="note warn">ใช้ไฟล์ <b>firmware.bin</b> จาก artifact <b>firmware-' + (st.env || "?") + '</b> เท่านั้น (ห้ามใช้ merged.bin) · ดับเครื่องยนต์ก่อนอัปเดต · ระหว่างอัปเดตห้ามปิดเกจ/ปิดแอป</div>';
  if (cfg.sim) return h + '<div class="note bad">โหมดจำลองอยู่ — อัปเดตจริงไม่ได้ (ปิดโหมดจำลองและต่อ Wi-Fi เกจก่อน)</div>';
  if (transport() === "ble") {                               // บลูทูธ: ไฟล์ใหญ่ส่งผ่าน Wi-Fi ของเกจ -> ใช้หน้าเว็บอัปเดตของเกจ (เสถียรกว่าส่งจากในแอป)
    h += oh("1) เปิด Wi-Fi ของเกจ", st.wf ? "เปิดอยู่" : "ปิดอยู่", st.wf ? obtn("wifioff", "ปิด Wi-Fi") : obtn("wifion", "เปิด Wi-Fi")) +
      '<div class="note">2) ในมือถือ เชื่อมต่อ Wi-Fi <b>NUI-GAUGE</b> (รหัส 12345678) — ถ้าถามว่าไม่มีอินเทอร์เน็ต ให้เลือกคงการเชื่อมต่อไว้ (ปิดเน็ตมือถือชั่วคราวช่วยให้เสถียรขึ้น)<br>' +
      '3) เปิดเบราว์เซอร์ไปที่ <b>http://192.168.4.1</b> → เลือกไฟล์ <b>firmware.bin</b> (หน้านั้นตรวจรุ่นจอให้) → อัปเดตเกจ<br>' +
      '4) เกจรีสตาร์ตเอง แล้วแอปจะต่อบลูทูธใหม่ ; อย่าลืมกด “ปิด Wi-Fi” เมื่อเสร็จ</div>';
    return h;
  }
  if (S.link !== "on") h += '<div class="note bad">ยังไม่ได้เชื่อมต่อเกจ</div>';
  h += oh("ไฟล์เฟิร์มแวร์ (.bin)", FW.buf ? FW.name + " · " + Math.round(FW.size / 1024) + " KB" : "ยังไม่ได้เลือกไฟล์", FW.busy ? "" : obtn("fwpick", FW.buf ? "เปลี่ยนไฟล์" : "เลือกไฟล์"));
  if (FW.buf) {
    if (FW.tag) h += okv("รุ่นในไฟล์", '<span class="hl">' + FW.tag.lcd + "</span> (" + FW.tag.env + ") v" + FW.tag.ver);
    h += '<div class="note ' + (v.k === "ok" ? "good" : "bad") + '">' + (v.k === "ok" ? "✓ " : v.k === "diff" ? "⚠ " : "✗ ") + v.txt + "</div>";
    if (v.k === "diff") h += oh("ยืนยันว่าตั้งใจเปลี่ยนไดร์เวอร์จอ", "ต้องกดยืนยันก่อนจึงจะอัปโหลดได้", obtn("fwforce", FW.force ? "✓ ยืนยันแล้ว" : "ยืนยัน", FW.force ? "grn" : "ghost"));
    const can = !FW.busy && S.link === "on" && (v.k === "ok" || (v.k === "diff" && FW.force));
    h += '<div style="padding:8px">' + obtn("fwgo", FW.busy ? "กำลังอัปโหลด…" : "อัปเดตเกจ", can ? "grn" : "dis") + "</div>";
  }
  if (FW.busy) h += '<div class="pbar"><i style="width:' + FW.up + '%"></i></div><div class="note">ส่งไฟล์ ' + FW.up + "% — จอเกจจะแสดงแถบความคืบหน้า</div>";
  if (FW.res) h += '<div class="note ' + (FW.res.ok ? "good" : "bad") + '">' + (FW.res.ok ? "✓ " : "✗ ") + FW.res.msg + "</div>";
  return h;
}

/* ============================================================
   ตั้งค่า
   ============================================================ */
const SETT = { ui: "ตั้งค่าการแสดงผล (UI)", log: "ตั้งค่าการเก็บข้อมูล / Log", veh: "เลือกโมเดลรถ / โปรโตคอล", conn: "การเชื่อมต่อ ECU / เกจ", alert: "แจ้งเตือน (เตือนความร้อน/น้ำมันหนา)", fw: "เฟิร์มแวร์เกจ / อัปเดต OTA", logo: "โลโก้หน้าบูตของเกจ", about: "เกี่ยวกับแอป" };
let setSub = null;
const oh = (t, sub, right) => '<div class="opt"><div class="t">' + t + (sub ? "<small>" + sub + "</small>" : "") + '</div><div class="r">' + (right || "") + "</div></div>";
const osw = (id, on) => '<div class="sw' + (on ? " on" : "") + '" data-sw="' + id + '"></div>';
const oseg = (id, arr, cur) => '<div class="seg">' + arr.map(a => '<button data-seg="' + id + '" data-v="' + a[0] + '" class="' + (String(a[0]) === String(cur) ? "on" : "") + '">' + a[1] + "</button>").join("") + "</div>";
const ostep = (id, val, unit) => '<button class="stepbtn" data-st="' + id + '" data-d="-1">−</button><span class="val num">' + val + (unit || "") + '</span><button class="stepbtn" data-st="' + id + '" data-d="1">+</button>';
const obtn = (act, label, cls) => '<button class="btn sm ' + (cls || "") + '" data-act="' + act + '">' + label + "</button>";
const okv = (k, v) => '<div class="kv"><span>' + k + "</span><b>" + v + "</b></div>";
function fmtUp(s) { return pad2(Math.floor(s / 3600)) + ":" + pad2(Math.floor(s / 60 % 60)) + ":" + pad2(Math.floor(s % 60)); }
const GPSTXT = { off: "ปิด", ok: "ได้สัญญาณ", wait: "รอสัญญาณ…", denied: "ไม่ได้รับอนุญาต", nosupport: "ใช้ไม่ได้ในหน้าเว็บนี้ (ต้องใช้แอป)", sim: "จำลอง" };
function renderSetSub() {
  const st = S.st || {}, box = $("#setOpts"); let h = "";
  switch (setSub) {
    case "ui":
      h = oh("ความสว่างหน้าจอเกจ", "ปรับที่ตัวเกจ (บันทึกในเกจ)", '<input type="range" min="10" max="255" value="' + (st.bri || 200) + '" data-rng="bri">') +
        oh("ภาษาหน้าจอเกจ", "", oseg("lang", [[0, "English"], [1, "ไทย"]], st.lang || 0)) +
        oh("ค้างหน้าจอแอปไว้", "ไม่ให้จอมือถือดับขณะใช้งาน", osw("wake", cfg.wake)) +
        oh("เริ่มโซนสีแดงของวงรอบ", "สีของวงรอบบนหน้า Home", ostep("redStart", cfg.redStart)) +
        oh("รอบสูงสุดของวงรอบ", "", oseg("rpmMax", [[10000, "10,000"], [11000, "11,000"], [12000, "12,000"], [14000, "14,000"]], cfg.rpmMax)) +
        oh("แสดงเต็มจอ", "", obtn("fs", "เต็มจอ"));
      break;
    case "log":
      h = oh("อัตราเก็บข้อมูลขณะ REC", "ครั้งต่อวินาที", oseg("logHz", [[1, "1 Hz"], [2, "2 Hz"], [5, "5 Hz"]], cfg.logHz)) +
        oh("เวลาสูงสุดต่อรอบ", "หยุดบันทึกอัตโนมัติเมื่อครบ", oseg("logMax", [[5, "5 นาที"], [10, "10"], [20, "20"], [30, "30"]], cfg.logMax)) +
        oh("เริ่ม/หยุด REC อัตโนมัติ", "เริ่มเมื่อเครื่องติด หยุดเมื่อดับเกิน 10 วินาที", osw("autoRec", cfg.autoRec)) +
        oh("บันทึกตารางแมพ AF ที่เกจ", "เกจบันทึก AF/INJ/IGT ตามรอบ×TPS ตลอดเวลา", osw("rec", st.rec)) +
        oh("เซฟ / ล้างตารางแมพที่เกจ", "จำนวนช่องที่มีข้อมูล " + (st.cells || 0), obtn("msave", "เซฟแมพ") + obtn("mclr", "ล้างแมพ", "red")) +
        oh("การไล่รถที่เก็บในแอป", sessions().length + " รายการ", obtn("csvlast", "ส่งออก CSV", "ghost") + obtn("clrsess", "ล้างทั้งหมด", "red"));
      break;
    case "veh":
      h = oh("รุ่นรถ (วิธีอ่านอุณหภูมิเครื่อง ECT)", "เลือกให้ตรงกับรถ มีผลกับค่าอุณหภูมิ", oseg("veh", [[1, "ออโต้ (Giorno)"], [2, "ออโต้ (CTS)"], [0, "เกียร์"]], st.veh != null ? st.veh : 1)) +
        oh("โปรโตคอล", "Honda PGM-FI K-Line 10400 baud 8N1", '<b style="color:#ffd400;font-size:22px">K-Line</b>') +
        oh("โหมดทดลองของเกจ (DEMO)", "ให้เกจจำลองค่า ใช้ทดสอบโดยไม่ต่อรถ", osw("demo", st.demo)) +
        oh("เปิดอ่าน ECU", "ปิดเพื่อหยุดสื่อสาร K-Line", osw("ecuOn", st.ecuOn));
      break;
    case "conn": {
      const L = S.live, es = S.link !== "on" ? "—" : !L ? "—" : ["ปิด", "กำลังเชื่อมต่อ", "เชื่อมต่อแล้ว", "โหมดทดลอง"][L.s];
      h = (LAST_STOP ? oh("⚠ ครั้งก่อนแอปหยุดทำงานตอนขั้น", String(LAST_STOP).replace(/[<>&]/g, ""), "") : "") + oh("ช่องทางเชื่อมต่อเกจ", transport() === "ble" ? "บลูทูธ (แนะนำ) — เสถียรกว่า และใช้เน็ต/แผนที่ในมือถือได้ตามปกติ" : "Wi-Fi ของเกจ (ต้องเปิด Wi-Fi เกจก่อน)", oseg("tr", [["ble", "บลูทูธ"], ["wifi", "Wi-Fi"]], transport())) +
        (transport() === "ble" ? oh("แอปที่เปิดอยู่เป็นแบบ", NATIVE ? "แอปมือถือ (ใช้บลูทูธได้)" : "⚠ เบราว์เซอร์/เว็บ )NUIHTML"
R"NUIHTML(— ใช้บลูทูธไม่ได้ ต้องติดตั้งไฟล์ APK ของแอป (nui-gauge-apk) แล้วเปิดแอป “NUI Gauge”", '<b style="color:' + (NATIVE ? "#2cf53a" : "#ff3b3b") + ';font-size:22px">' + (NATIVE ? "APP" : "WEB") + "</b>") : "") +
        (transport() === "ble" ? oh("เกจที่จำไว้", cfg.bleId ? "จำเกจไว้แล้ว — เชื่อมต่ออัตโนมัติ" : "ยังไม่ได้เลือก (กด “เลือกเกจ” แล้วเลือก NUI-GAUGE)", obtn("blepick", cfg.bleId ? "เลือกเกจใหม่" : "เลือกเกจ")) : "") +
        (transport() === "ble" && NATIVE ? oh("โปรไฟล์บลูทูธ (จับคู่กับมือถือ)",
          (st.hid == null ? "ต่อเกจก่อน" : st.hid ? "เกจเปิดโปรไฟล์ HID อยู่ — มือถือเห็น NUI-GAUGE ในตั้งค่า > บลูทูธ" : "เกจปิดโปรไฟล์ HID (BLE ล้วน) — แอปต่อได้ แต่ไม่ขึ้นในตั้งค่าบลูทูธมือถือ") +
          (st.hid != null && !!st.hidn !== !!st.hid ? " | ⚠ รอรีสตาร์ตเกจเพื่อใช้ค่าใหม่" : "") +
          " | จับคู่ในมือถือ: " + (BLE.bonded == null ? "--" : BLE.bonded ? "จับคู่แล้ว" : "ยังไม่ได้จับคู่") + " | เกจจำไว้ " + (st.bnd != null ? st.bnd : "--") + " เครื่อง" + (st.enc ? " | ลิงก์เข้ารหัสแล้ว" : ""),
          (st.hid ? obtn("bondgo", BLE.bonding ? "กำลังจับคู่…" : BLE.bonded ? "จับคู่แล้ว" : "จับคู่เลย") : "") + obtn("hidtog", st.hidn ? "ปิดโปรไฟล์" : "เปิดโปรไฟล์", "ghost")) +
          oh("ลืมการจับคู่ / รีสตาร์ตเกจ", "ใช้เมื่อมือถือค้างที่ “กำลังจับคู่” หรือจับคู่แล้วต่อไม่ติด (แล้วลืม NUI-GAUGE ในตั้งค่าบลูทูธมือถือด้วย) | ฉุกเฉิน: กดปุ่ม BOOT ที่บอร์ดค้าง 3 วินาทีใน 20 วินาทีแรกหลังเปิดเกจ",
            obtn("bondclr", "ลืมการจับคู่", "red") + obtn("gaugerb", "รีสตาร์ตเกจ", "ghost")) : "") +
        oh("สถานะเกจ", S.link === "on" ? "ต่อผ่าน" + (transport() === "ble" ? "บลูทูธ" : " Wi-Fi " + (st.ssid || "NUI-GAUGE")) + " แล้ว" : "ยังไม่ได้เชื่อมต่อ", '<b style="color:' + (S.link === "on" ? "#2cf53a" : "#ff3b3b") + ';font-size:24px">' + (cfg.sim ? "จำลอง" : S.link === "on" ? "ONLINE" : "OFFLINE") + "</b>") +
        (transport() === "ble" && S.link !== "on" && !cfg.sim ? oh("ข้อความล่าสุดจากบลูทูธ", String(BLE.err || "กำลังรอ/ยังไม่มีข้อผิดพลาด").replace(/[<>&]/g, "")) +
          oh("ขั้นตอนล่าสุด", BLE.log.length ? BLE.log.join("  ›  ").replace(/[<>&]/g, "") : "ยังไม่เริ่มต่อ — กด “เลือกเกจ”") : "") +
        oh("สถานะ ECU", "จำนวนมือถือที่ต่อเกจ: " + (st.cl != null ? st.cl : "--"), '<b style="color:#ffd400;font-size:24px">' + es + "</b>") +
        (transport() === "ble" ? "" : oh("ที่อยู่เกจ (IP)", "ค่าเริ่มต้น 192.168.4.1 — Wi-Fi: NUI-GAUGE", '<input type="text" id="ipIn" inputmode="decimal" autocomplete="off" autocapitalize="off" spellcheck="false" placeholder="192.168.4.1" value="' + (cfg.ip || "") + '">' + obtn("reconn", "เชื่อมต่อใหม่"))) +
        oh("ต่อ ECU ใหม่", "เริ่มเซสชัน K-Line อีกครั้ง", obtn("ecure", "ต่อ ECU ใหม่")) +
        oh("Wi-Fi ของเกจ", st.wf ? "เปิดอยู่ (ชื่อ " + (st.ssid || "NUI-GAUGE") + ") — ปิดเมื่อใช้งานเสร็จ" : "ปิดอยู่ (เปิดเฉพาะตอนอัปเดตเฟิร์มแวร์ OTA)", st.wf ? obtn("wifioff", "ปิด Wi-Fi") : obtn("wifion", "เปิด Wi-Fi")) +
        oh("ใช้ GPS มือถือวัดความเร็ว", "สถานะ: " + (GPSTXT[S.gps.state] || "--"), osw("gps", cfg.gps)) +
        oh("แหล่งความเร็วบนหน้าจอเกจ", "แอปใช้ GPS มือถือเสมอ", oseg("spd", [[0, "อัตโนมัติ"], [1, "ECU"], [2, "มือถือ"]], st.spd || 0)) +
        oh("โหมดจำลองในแอป", "ดูหน้าตาแอปโดยไม่ต้องต่อเกจ", osw("sim", cfg.sim));
    } break;
    case "alert":
      h = oh("เตือนเครื่องร้อน", "เกจเตือนที่จอด้วย", osw("tOn", st.tOn)) + oh("อุณหภูมิที่เตือน", "", ostep("tC", st.tC != null ? st.tC : 110, "°C")) +
        oh("เตือนเปลี่ยนเกียร์", "", osw("sOn", st.sOn)) + oh("รอบที่เตือน", "", ostep("sR", st.sR != null ? st.sR : 9000)) +
        oh("เตือนผสมบาง (AF สูง)", "ตอนคันเร่ง ≥60% ในแอป", osw("afLeanOn", cfg.afLeanOn)) + oh("AF บางกว่า", "", ostep("afLean", cfg.afLean.toFixed(1))) +
        oh("เตือนน้ำมันหนา (AF ต่ำ)", "", osw("afRichOn", cfg.afRichOn)) + oh("AF หนากว่า", "", ostep("afRich", cfg.afRich.toFixed(1))) +
        oh("เตือนแบตเตอรี่ต่ำ", "", osw("battOn", cfg.battOn)) + oh("แรงดันต่ำกว่า", "", ostep("battLow", cfg.battLow.toFixed(1), " V")) +
        oh("สั่นเมื่อเตือน", "", osw("vib", cfg.vib)) + oh("เสียงบี๊บเมื่อเตือน", "", osw("beep", cfg.beep)) + oh("ทดสอบการแจ้งเตือน", "", obtn("testal", "ทดสอบ"));
      break;
    case "fw": h = fwHtml(); break;
    case "logo": h = logoHtml(); break;
    case "about":
      h = '<div class="about"><svg class="logo" style="height:64px" viewBox="0 0 270 52">' + $(".logo").innerHTML + '</svg><div style="font-size:24px;font-weight:700">Nui Smart Gauge</div><div class="note">เวอร์ชันแอป 2.0.0 — เกจส่งเฉพาะค่า หน้าจอวาดบนมือถือ</div></div>' +
        '<div class="box">' + okv("รุ่นบอร์ด / จอ", (st.brd || "--") + " / " + (st.lcd || "--")) + okv("เฟิร์มแวร์เกจ", st.fw ? "v" + st.fw + " (" + (st.env || "") + ")" : "--") + okv("รหัส ECU", st.id || "--") + okv("จำนวนแฟลช ECU", st.fl >= 0 && st.fl != null ? st.fl : "--") + okv("อัตราอ่าน ECU", st.rate != null ? fx(st.rate, 1) + " Hz" : "--") + okv("ข้อผิดพลาดการอ่าน", st.err != null ? st.err : "--") +
        okv("หน่วยความจำว่างของเกจ", st.heap ? Math.round(st.heap / 1024) + " KB" : "--") + okv("เกจเปิดมานาน", st.up != null ? fmtUp(st.up) : "--") + okv("Wi-Fi เกจ", st.ssid || "--") + okv("ตัวอย่างแมพที่เกจ", st.pts != null ? st.pts : "--") + "</div>" +
        '<div class="note">ค่า MAP / IAT / ความเร็วจาก ECU แสดงเมื่อเกจส่งมา; ความเร็วบนแอปใช้ GPS มือถือ</div>';
      break;
  }
  if (box._h !== h) { box.innerHTML = h; box._h = h; injectIcons(box); }
}
function openSet(k) {
  setSub = k; $("#setList").style.display = k ? "none" : "flex"; $("#setOpts").style.display = k ? "flex" : "none";
  if (k === "fw") fwLoadInfo();
  $("#setOpts")._h = null; if (k) renderSetSub(); updateTitle(); S.dirty = true;
}
const STEPS = { redStart: [500, 3000, null], tC: [1, 60, 150], sR: [100, 3000, 12000], afLean: [.5, 13, 20], afRich: [.5, 8, 13], battLow: [.2, 9, 13] };
function initSettings() {
  $$("[data-set]").forEach(b => b.onclick = () => openSet(b.dataset.set));
  const box = $("#setOpts");
  box.addEventListener("click", async e => {
    const t = e.target.closest("[data-sw],[data-seg],[data-st],[data-act]"); if (!t) return;
    if (t.dataset.sw === "lgdith") { LG.dither = !LG.dither; lgBuild(); }
    else if (t.dataset.seg === "lgfit") { LG.fit = t.dataset.v; lgBuild(); }
    else if (t.dataset.sw) {
      const k = t.dataset.sw, G = ["rec", "tOn", "sOn", "demo", "ecuOn"];
      if (G.includes(k)) { const nv = S.st[k] ? 0 : 1; S.st[k] = nv; send("P " + (k === "ecuOn" ? "ecu" : k) + " " + nv); }
      else { cfg[k] = !cfg[k]; saveCfg(); if (k === "wake") wakeKick(); if (k === "gps") { cfg.gps ? gpsKick() : gpsStop(); } if (k === "sim") { connect(); } }
    } else if (t.dataset.seg) {
      const k = t.dataset.seg, v = +t.dataset.v;
      if (k === "tr") { cfg.tr = t.dataset.v; saveCfg(); connect(); toast(cfg.tr === "ble" ? "ใช้บลูทูธ" : "ใช้ Wi-Fi"); }
      else if (["lang", "veh", "spd"].includes(k)) gset(k, v); else { cfg[k] = v; saveCfg(); if (k === "rpmMax") { buildDial(); } }
    } else if (t.dataset.st) {
      const k = t.dataset.st, d = +t.dataset.d, sp = STEPS[k], isG = ["tC", "sR"].includes(k), cur = isG ? (S.st[k] || 0) : cfg[k], mx = sp[2] == null ? cfg.rpmMax : sp[2];
      const nv = clamp(+(cur + d * sp[0]).toFixed(2), sp[1], mx);
      if (isG) gset(k, nv); else { cfg[k] = nv; saveCfg(); if (k === "redStart") buildDial(); }
    } else if (t.dataset.act) {
      const a = t.dataset.act;
      if (a === "fs") { const d = document.documentElement; try { (d.requestFullscreen || d.webkitRequestFullscreen).call(d); } catch (x) {} }
      else if (a === "blepick") { HOLD = false; cfg.bleId = ""; saveCfg(); connect(); }
      else if (a === "bondgo") { bleBondNow(); }
      else if (a === "hidtog") { const on = S.st.hidn ? 0 : 1; if (send("H " + on)) toast(on ? "สั่งเปิดโปรไฟล์ HID แล้ว — กด “รีสตาร์ตเกจ” เพื่อใช้ค่าใหม่" : "สั่งปิดโปรไฟล์ HID แล้ว — กด “รีสตาร์ตเกจ” เพื่อใช้ค่าใหม่", 5000); else toast("ยังไม่ได้เชื่อมต่อเกจ"); }
      else if (a === "bondclr") { if (await confirmBox("ลบ)NUIHTML"
R"NUIHTML(รายการจับคู่ทั้งหมดที่เกจ?\nจากนั้นให้ไปตั้งค่า > บลูทูธ ของมือถือ แล้วกด “ลืมอุปกรณ์” NUI-GAUGE ด้วย จึงจับคู่ใหม่", "ลืมการจับคู่")) { if (send("H c")) { BLE.bonded = false; toast("ลืมการจับคู่ที่เกจแล้ว — อย่าลืมลบ NUI-GAUGE ในตั้งค่าบลูทูธมือถือ", 6000); } else toast("ยังไม่ได้เชื่อมต่อเกจ"); } }
      else if (a === "gaugerb") { if (await confirmBox("รีสตาร์ตเกจ? (ใช้ ~5 วินาที แอปจะต่อกลับเอง)", "รีสตาร์ต")) { if (send("H r")) toast("กำลังรีสตาร์ตเกจ…", 4000); else toast("ยังไม่ได้เชื่อมต่อเกจ"); } }
      else if (a === "wifion") { if (send("W 1")) toast("สั่งเปิด Wi-Fi เกจแล้ว — รอ 5 วินาที"); else toast("ยังไม่ได้เชื่อมต่อเกจ"); }
      else if (a === "wifioff") { if (send("W 0")) toast("สั่งปิด Wi-Fi เกจแล้ว"); else toast("ยังไม่ได้เชื่อมต่อเกจ"); }
      else if (a === "logopick") { $("#lgFile").value = ""; $("#lgFile").click(); }
      else if (a === "logodl") { lgDownload(); }
      else if (a === "logocopy") { lgCopy(); }
      else if (a === "logodel") { lgDelete(); }
      else if (a === "fwpick") { $("#fwFile").value = ""; $("#fwFile").click(); }
      else if (a === "fwforce") { FW.force = !FW.force; }
      else if (a === "fwgo") { const v = fwVerdict(); if (!FW.busy && S.link === "on" && (v.k === "ok" || (v.k === "diff" && FW.force)) && await confirmBox("อัปเดตเฟิร์มแวร์เกจเป็น " + FW.tag.lcd + " (" + FW.tag.env + ") v" + FW.tag.ver + " ?\nห้ามปิดเกจหรือถอดสายระหว่างอัปเดต", "เริ่มอัปเดต")) fwUpload(); }
      else if (a === "msave") { send("P ms 1"); toast("สั่งเกจเซฟแมพแล้ว"); }
      else if (a === "mclr") { if (await confirmBox("ล้างตารางแมพที่เกจบันทึกไว้ทั้งหมด?", "ล้างแมพ")) { gset("mc", 1); toast("ล้างแมพแล้ว"); } }
      else if (a === "csvlast") { const v = driveView(); if (v.rows.length) exportCsv(v.rows); else toast("ยังไม่มีข้อมูลไล่รถ"); }
      else if (a === "clrsess") { if (await confirmBox("ลบการไล่รถที่เก็บไว้ทั้งหมด?", "ลบทั้งหมด")) { LS.del("nui.sess"); DV.viewId = null; toast("ลบแล้ว"); } }
      else if (a === "reconn") { cfg.ip = ($("#ipIn").value || "").trim(); saveCfg(); connect(); toast("กำลังเชื่อมต่อใหม่…"); }
      else if (a === "ecure") { if (S.link === "on") { send("C n"); toast("สั่งต่อ ECU ใหม่"); } else toast("ยังไม่ได้เชื่อมต่อเกจ"); }
      else if (a === "testal") { const o = { s: 3, rpm: 9500, tps: 70, eot: 118, bat: 13, lt: 1, st: 1, md: 1, ta: 1, sa: 1, bn: 0, af: 13, o2: .5, spk: 20, inj: 3, duty: 10, tv: 3 }; alertCheck(o, nowMs()); setTimeout(() => { $("#alertbar").innerHTML = ""; $("#alertbar").style.display = "none"; AL.act = {}; }, 2500); }
    }
    $("#setOpts")._h = null; renderSetSub(); S.dirty = true;
  });
  $("#lgFile").addEventListener("change", e => lgPicked(e.target.files && e.target.files[0]));
  $("#fwFile").addEventListener("change", e => fwPicked(e.target.files && e.target.files[0]));
  box.addEventListener("change", e => { const r = e.target.dataset.rng; if (r) gset(r, +e.target.value); });
  window.onStatus = () => { if (S.page === "settings" && setSub && !(document.activeElement && document.activeElement.tagName === "INPUT")) renderSetSub(); S.dirty = true; };
}

/* ============================================================
   การนำทาง + วาดหน้าจอ
   ============================================================ */
const TITLES = { home: "", afmap: "ตารางเก็บค่า AF รายละเอียด", dtc: "DTC และสถานะเซ็นเซอร์", sensors: "Sensors และข้อมูลเครื่อง", drive: "ไล่รถตามมอก & วิเคราะห์อาการ", speed: "วัดความเร็ว GPS (ระยะ 100–1000 เมตร)", settings: "ตั้งค่าต่างๆ" };
function updateTitle() { $("#ttl").textContent = S.page === "settings" && setSub ? SETT[setSub] : TITLES[S.page]; }
function go(p) {
  if (p === S.page && p === "settings" && setSub) { openSet(null); return; }
  S.page = p; document.body.dataset.page = p;
  $$(".view").forEach(v => v.classList.toggle("on", v.id === "v-" + p));
  $$("#nav .nb").forEach(b => b.classList.toggle("on", b.dataset.go === p));
  if (p === "settings") openSet(null);
  updateTitle();
  if (p === "afmap") { buildAfTableIfNeeded(); setAfTab(AFS.tab); send("Q m"); }
  if (p === "dtc") send("Q d");
  S.dirty = true; setTimeout(() => { S.dirty = true; }, 60);
}
function render() {
  const now = new Date(); put("clock", pad2(now.getHours()) + ":" + pad2(now.getMinutes()));
  switch (S.page) {
    case "home": renderHome(); break;
    case "afmap": renderAf(); break;
    case "dtc": renderDtc(); break;
    case "sensors": renderSensors(); break;
    case "drive": renderDrive(); break;
    case "speed": renderSpeed(); break;
  }
  if (S.page !== "dtc") renderDtcList();
  if (S.page !== "home") renderHomeStatusOnly();
}
function renderHomeStatusOnly() { /* ป้ายตัวเลข DTC ถูกอัปเดตใน renderDtcList */ }
let lastR = 0;
function loop(t) { requestAnimationFrame(loop); if (t - lastR < 45) return; if (!S.dirty && t - lastR < 400) return; lastR = t; S.dirty = false; try { render(); } catch (e) { console.error(e); } }

/* ---------- เริ่มระบบ ---------- */
injectIcons(document);
layout();
buildDial(); initAf(); initDtc(); initDrive(); initSettings(); initSpeed();
$$("[data-go]").forEach(b => b.onclick = () => go(b.dataset.go));
$("#btnBack").onclick = () => { if (S.page === "settings" && setSub) openSet(null); else go("home"); };
window.onRelayout = () => { S.dirty = true; setTimeout(() => { S.dirty = true; }, 80); };
go(QS.get("page") || "home");
if (QS.get("sub")) openSet(QS.get("sub"));
if (QS.get("tab") && S.page === "afmap") setAfTab(QS.get("tab"));
if (QS.get("dv")) setDvTab(QS.get("dv"));
if (QS.get("dt")) setDtTab(QS.get("dt"));
connect(); wakeKick(); gpsKick();
requestAnimationFrame(loop);
window.NUI = { S, cfg, go, onMsg, simLive };

</script>
</body>
</html>
)NUIHTML";
