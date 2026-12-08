// ---------------------------------------------------------------- theme colours and rainbow, as in the other modes
const THEMES=['#4ade80','#2dd4bf','#60a5fa','#a78bfa','#f472b6','#fb923c','#facc15'];let theme=0,rainbow=false;
function paint(){document.documentElement.style.setProperty('--th',THEMES[theme]);
 document.querySelectorAll('#dots i').forEach((d,i)=>d.classList.toggle('on',i===theme&&!rainbow));document.getElementById('rainbow').classList.toggle('off',!rainbow);
 let n=0;document.querySelectorAll('.fd,.lb,.pb').forEach(el=>{if(rainbow)el.style.setProperty('--th',THEMES[(n++)%7]);else el.style.removeProperty('--th')})}
document.getElementById('dots').innerHTML=THEMES.map((c,i)=>`<i data-i="${i}" style="--c:${c}"></i>`).join('');
document.getElementById('dots').addEventListener('click',e=>{const d=e.target.closest('i');if(d){theme=+d.dataset.i;rainbow=false;paint()}});
document.getElementById('rainbow').onclick=()=>{rainbow=!rainbow;paint()};

const ICON={
 night:'<path d="M5 15c0-8 24-8 24 0"/><path d="M5 15h24" stroke-width="2.4"/><path d="M15 17v9M19 17v9"/><path d="M11 18v5M23 18v5" opacity=".5"/>',
 fairy:'<path d="M5 14c0-7 24-7 24 0z"/><path d="M15 14c-1 5-1 9-2 12h8c-1-3-1-7-2-12"/><circle cx="12" cy="11.5" r=".8"/><circle cx="18" cy="10.5" r=".8"/><circle cx="23" cy="12" r=".8"/>',
 dusk:'<path d="M3 20h28"/><path d="M9 20a8 8 0 0 1 16 0"/><path d="M17 6v3M7 10l2 2M27 10l-2 2"/><path d="M6 24h22M10 27h14"/>',
 black:'<path d="M10 6h14l-2 6H12z"/><path d="M12 12v5h10v-5"/><path d="M14 17v8h6v-8"/><path d="M5 9l3 2M29 9l-3 2M17 2v2"/>',
 neon:'<path d="M6 15c0-8 22-8 22 0"/><path d="M6 15h22"/><path d="M15 18v8M19 18v8"/><path d="M13 26h8"/>',
 grove:'<path d="M3 15c0-6 14-6 14 0z"/><path d="M9 15v11M11 15v11"/><path d="M19 19c0-4 10-4 10 0z"/><path d="M23.5 19v7"/><path d="M2 26h30"/>',
 woods:'<path d="M7 3v23M11 3v23"/><path d="M21 3v23M26 3v23"/><path d="M2 26h30"/><path d="M14 22c0-2 5-2 5 0z"/><path d="M16.5 22v4"/>',
 meadow:'<path d="M2 26h30"/><path d="M8 26v-9"/><circle cx="8" cy="14" r="3"/><path d="M17 26v-6"/><circle cx="17" cy="17.5" r="2.5"/><path d="M26 26v-10"/><circle cx="26" cy="13" r="3"/><path d="M12 26l1-5M22 26l-1-4"/>',
 giants:'<path d="M2 12c0-10 30-10 30 0z"/><path d="M14 12c-1 6-1 10-2 15h10c-1-5-1-9-2-15"/><path d="M2 27h30"/>',
 marsh:'<path d="M2 20c3-2 5 2 8 0s5 2 8 0s5 2 8 0s4 1 6 0"/><path d="M4 25c3-2 5 2 8 0s5 2 8 0s5 2 8 0"/><path d="M9 15c0-5 9-5 9 0z"/><path d="M13.5 15v4"/><path d="M24 17V6M24 9l3-3M24 12l-3-3"/>',
 c0:'<path d="M6 12c0-5 8-5 8 0zM10 12v9"/><path d="M19 13l4-7 4 7zM23 13v8"/><path d="M3 24h28" opacity=".5"/>',
 c1:'<path d="M5 16C5 4 29 4 29 16Z"/><path d="M15.5 16v9M18.5 16v9"/>',c2:'<path d="M3 15c3-5 25-5 28 0z"/><path d="M15.5 15v10M18.5 15v10"/>',
 c3:'<path d="M8 17c2-2 6-8 9-13c3 5 7 11 9 13z"/><path d="M16 17v8M18 17v8"/>',c4:'<path d="M4 16c2-3 8-4 10-4c1-4 5-4 6 0c2 0 8 1 10 4z"/><path d="M15.5 16v9M18.5 16v9"/>',
 c5:'<path d="M5 7c6-2 18-2 24 0c-5 3-9 9-10.5 18h-3C14 16 10 10 5 7z"/><path d="M12 9l4 9M22 9l-4 9M17 8v10" opacity=".6"/>',
 t0:'<path d="M6 25V12M6 12c-2-3-4-3-5-1M6 12c2-3 4-3 5-1"/><path d="M16 25V5M16 9l-4-3M16 12l4-4"/><path d="M27 25v-4M27 6l-4 6h2l-3 5h10l-3-5h2z"/>',
 t1:'<path d="M12 3c0 10-2 16-5 22h20c-3-6-5-12-5-22"/><path d="M15 8v9M19 6v12" opacity=".6"/>',
 t2:'<path d="M17 25V11"/><path d="M17 11c-4-5-10-4-12-1M17 11c4-5 10-4 12-1M17 11c-3-7-8-8-11-7M17 11c3-7 8-8 11-7M17 11V4"/>',
 t3:'<path d="M17 25v-4"/><path d="M17 3l-5 7h3l-5 6h4l-5 5h16l-5-5h4l-5-6h3z"/>',
 t4:'<path d="M17 25V15M17 19l-4-3M17 17l4-3"/><path d="M9 13c-4-1-3-6 1-6c0-4 6-5 8-2c3-2 8 1 6 4c4 1 3 6-1 6c-2 2-12 2-14-2z"/>'};
