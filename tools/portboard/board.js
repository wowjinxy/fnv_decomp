'use strict';
const site = typeof PortboardSite==='undefined'?null:PortboardSite;
const $ = selector => document.querySelector(selector);
const main = $('main');
const num = n => Number(n).toLocaleString('en-US');
const esc = v => String(v??'').replace(/[&<>"']/g, c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const when = stamp => new Date(stamp).toLocaleString('en-US',{month:'short',day:'numeric',hour:'numeric',minute:'2-digit'});
const pc = s => s.replace(/^int(\d+).*$/,'E$1');
const tag = (text, tone='')=>`<span class="pill ${tone}">${esc(text)}</span>`;
const glyphs = {
 overview:'M3 3h7v7H3zM14 3h7v7h-7zM3 14h7v7H3zM14 14h7v7h-7z',
 linker:'M10 14a5 5 0 0 0 7 0l3-3a5 5 0 0 0-7-7l-2 2M14 10a5 5 0 0 0-7 0l-3 3a5 5 0 0 0 7 7l2-2',
 libraries:'m3 7 9-4 9 4-9 4zM3 12l9 4 9-4M3 17l9 4 9-4',
 audit:'M8 7l-5 5 5 5m8-10 5 5-5 5M14 4l-4 16',
 activity:'M3 12a9 9 0 1 0 3-6.7L3 8M3 3v5h5m4-1v5l3 2',
 tasks:'M5 4h14a2 2 0 0 1 2 2v12a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2M9 4v16M15 4v16',
 branch:'M5 4v14m0-3c0-6 14-1 14-8M2 4a3 3 0 1 1 6 0 3 3 0 1 1-6 0m0 15a3 3 0 1 1 6 0 3 3 0 1 1-6 0M16 5a3 3 0 1 1 6 0 3 3 0 1 1-6 0',
 refresh:'M20 11a8 8 0 0 0-14-5L3 9M3 4v5h5m-4 4a8 8 0 0 0 14 5l3-3m0 5v-5h-5',
 arrow:'M4 12h15m-6-6 6 6-6 6', check:'m5 12 4 4L19 6', stop:'M6 6l12 12M6 18 18 6',
 clock:'M12 3a9 9 0 1 0 0 18 9 9 0 1 0 0-18M12 7v5l3 2',half:'M12 3a9 9 0 1 0 0 18 9 9 0 1 0 0-18M12 3v18',
};
const ico = name=>`<svg aria-hidden="true" viewBox="0 0 24 24"><path d="${glyphs[name]}"/></svg>`;
const pages={overview:'Overview',linker:'Linker queue',libraries:'Libraries',audit:'Source audit',activity:'History',tasks:'Task board'};
let s, latest, page, metric='missing', sources, tasks, timer, message, queryId=0, auditPage=1, area=4;
const metrics={missing:'Unresolved',duplicates:'Duplicates',startup:'Startup'};
const active = ()=>s.claims.filter(t=>t.status==='active');
const claimFor = t=>active().find(c=>(c.address && c.address===t.address)||(c.symbol && c.symbol===t.name)||
    (c.path && t.path && c.path.toLowerCase()===t.path.toLowerCase()));
const link = (key,name)=>`<a class="link" href="#${key}">${name} ${ico('arrow')}</a>`;
const title = (name,sub,side='')=>`<div class="heading between"><div><h1>${name}</h1><p>${sub}</p></div>${side}</div>`;
async function api(route, data) {
 if(site)return site.api(route);
 const res = await fetch('/api/'+route,data===undefined?{}:{
    method:'POST',headers:{'Content-Type':'application/json','X-Portboard':'1'},body:JSON.stringify(data)});
 if(!res.ok) throw Error((await res.json()).error||'Request failed');
 return res.json();
}
function toast(text){
 $('#toast').textContent=text;
 clearTimeout(message);
 message=setTimeout(()=>$('#toast').textContent='',4400);
}

function chrome(){
 const n=active().length;
 $('nav').innerHTML=Object.keys(pages).map(k=>`${k==='overview'?'<div class="eyebrow">Workspace</div>':k==='activity'?'<div class="eyebrow">Coordination</div>':''}
   <a href="#${k}" ${page===k?'aria-current="page"':''}>${ico(k)}${pages[k]}${k==='tasks'&&n?tag(n):''}</a>`).join('');
 $('#branch').innerHTML=`<div>${ico('branch')} Local branch</div><code>${esc(s.branch||'detached HEAD')}</code><div class="hash">${esc(s.current.slice(0,8))}</div>`;
 $('#crumb').innerHTML=`<strong>Fallout: New Vegas</strong><span>/</span> ${pages[page]}`;
 if(site)return site.chrome();
 $('#sync').textContent=s.busy?'Indexing…':(s.saved?'Saved snapshot · ':'Indexed ')+when(s.generated);
 $('#refresh').innerHTML=ico('refresh')+'Refresh';
 $('#refresh').disabled=!!s.busy;
 $('#notices').innerHTML=[s.error&&'Index not updated: '+s.error,
   s.saved&&'Shared snapshot only. Refresh with local reports to search symbols and files.',
   s.current!==latest.sha&&'HEAD '+s.current.slice(0,8)+' has no accepted link. Showing '+latest.label+' · '+(latest.sha||'unmapped').slice(0,8)+'.'
 ].filter(Boolean).map(x=>`<div>${esc(x)}</div>`).join('');
}
async function sync(first=false){
 clearTimeout(timer);
 try{
   const prev=s;
   s=await api('state');
   latest=s.history.at(-1);
   if(first || prev?.generated!==s.generated || prev?.saved!==s.saved){
      sources=null;
      render();
   } else {
      chrome();
      if(page==='tasks' && JSON.stringify(s.claims)!==JSON.stringify(prev.claims)) taskBoard();
      if(page==='activity' && s.current!==prev.current) historyPage();
   }
 }catch(e){toast('Unable to sync · '+e.message)}
 if(!site)timer=setTimeout(()=>sync(!s),s?.busy?1600:15000);
}
function kpi(name,value,base,to,detail){
 const diff=base-value;
 return `<a href="#${to}" class="kpi panel"><div>${name}${ico('arrow')}</div><strong>${num(value)}</strong>
    <footer><b class="${diff<0?'bad':'good'}">${diff<0?'↑':'↓'} ${num(Math.abs(diff))}</b> ${detail||'from '+num(base)}</footer></a>`;
}
function overview(){
 const m=s.modular, ok=latest.exit===0, d=latest.delta;
 const stages=[
   [latest.inputs?'check':'clock','Win32 compilation',latest.objects?num(latest.objects)+' objects':'Unverified'],
   [ok?'check':'stop','Full executable',ok?'Linked':latest.exit?'LNK'+latest.exit:'No result'],
   ['clock','Game startup','Unverified'],
   ['half','Runtime tests','Isolated'],
   ['half','D3D9 rendering','Pixel test']
 ];
 main.innerHTML=title('Build overview',`Strict Win32 link · ${latest.label} <span class="sep">/</span> <code>${esc(latest.sha?.slice(0,8)||'unmapped')}</code>`,
   tag(ok?'Executable linked':'Full link blocked',ok?'green':'orange'))+
   `<div class="grid stats">
     ${kpi('Unresolved names',latest.missing,s.base.missing,'linker?group=missing')}
     ${kpi('Duplicate names',latest.duplicates,s.base.duplicates,'linker?group=duplicates')}
     ${kpi('Startup blockers',latest.startup,s.base.startup,'linker?group=startup')}
     ${kpi('Modular unresolved',m.combined.missing,s.base.modular,'libraries','net · '+esc(pc(m.source)))}
    </div>
    <div class="grid center"><section class="panel plot">
      <div class="between"><h2>Link history</h2><div class="tabs">${Object.entries(metrics).map(([k,v])=>`<button data-metric="${k}">${v}</button>`).join('')}</div></div>
      <div id="plot"></div></section>
    <section class="panel stages"><h2>Build milestones</h2>${stages.map(([i,n,v])=>
      `<div><span class="round ${i}">${ico(i)}</span>${n}<b>${v}</b></div>`).join('')}
      <p>Isolated tests don’t verify game startup or a rendered game scene.</p>
    </section></div>
    <div class="grid center"><section class="panel recent"><div class="between"><h2>Recent checkpoints</h2>${link('activity','View history')}</div>
    ${s.history.slice(-4).reverse().map(h=>`<a href="#activity?label=${h.label}"><code>${h.label}</code><span>${esc(h.title||h.key)}</span>${change(h)}</a>`).join('')}</section>
    <section class="panel focus"><h2>Review queue</h2><strong>${s.scan?num(s.candidates):'—'}</strong>
      <p>Unresolved names with one compiled candidate at the same address. Check the types and behavior before merging.</p>
      ${link('linker?group=single','Inspect candidates')}</section></div>
    <p class="fine">Counts are distinct linker names, not functions or game completion. Startup is a depth-six subset of the full link. Modular coverage changes over time.</p>`;
 chart();
}
function change(h){
 if(!h.delta) return tag(h.coverageChange?'Coverage changed':'No delta');
 const {added,removed}=h.delta.missing;
 const extra=Object.values(h.delta).some(v=>v.added.length);
 return `<span class="delta">${tag('−'+removed.length,'green')}${tag('+'+added.length,added.length?'red':'')}${extra?tag('Review','orange'):''}</span>`;
}

function historyAxis(rows){
 const times=rows.map(row=>Date.parse(row.date));
 const start=times[0], duration=times.at(-1)-start;
 // Some older links have no matching Git record. Never invent a timestamp.
 const timed=times.every((t,i)=>Number.isFinite(t)&&(!i||t>=times[i-1])) &&
             (duration>0||rows.length===1);
 const positions=times.map((t,i)=>{
   if(rows.length===1)return 0.5;
   return timed ? (t-start)/duration : i/(rows.length-1);
 });
 function nearest(fraction){
   let i=0;
   while(i+1<positions.length && fraction>=(positions[i]+positions[i+1])/2)i++;
   return i;
 }
 function ticks(count){
   const n=Math.min(rows.length,count);
   return Array.from({length:n},(_,i)=>{
     const x=n===1 ? 0.5 : i/(n-1);
     if(!timed)return {x,label:esc(rows[nearest(x)].label)};
     const date=new Date(start+x*duration);
     const day=date.toLocaleDateString('en-US',{month:'short',day:'numeric'});
     const time=date.toLocaleTimeString('en-US',{hour:'numeric',minute:'2-digit'});
     return {x,label:day+'<br> '+time};
   });
 }
 return {timed,positions,nearest,ticks,times};
}

function chart(){
 document.querySelectorAll('[data-metric]').forEach(b=>b.setAttribute('aria-pressed',b.dataset.metric===metric));
 const a=s.history, values=a.map(x=>x[metric]), lo=Math.min(...values), hi=Math.max(...values);
 const step=Math.max(1,Math.ceil((hi-lo)/4)), base=lo;
 const axis=historyAxis(a);
 const xy=i=>[8+axis.positions[i]*980,6+(1-(values[i]-base)/(4*step))*188];
 const pts=a.map((_,i)=>xy(i).join(',')).join(' ');
 const grid=Array.from({length:5},(_,i)=>`<div class="tick" style="top:${3+i*23.5}%">${num(base+(4-i)*step)}</div>`).join('');
 const diff=values[0]-values.at(-1);
 const measure=metric==='duplicates'?'duplicate names':metrics[metric].toLowerCase()+' names';
 $('#plot').innerHTML=`<p>${num(Math.abs(diff))} ${diff>=0?'fewer':'more'} ${measure} across ${a.length} checkpoints${axis.timed?' · Local&nbsp;time':''}</p>
 <div class="chart" tabindex="0" role="slider" aria-label="Inspect checkpoint" aria-valuemin="0" aria-valuemax="${a.length-1}">
 ${grid}<svg preserveAspectRatio="none" viewBox="0 0 1000 200" aria-hidden="true">
 <defs><linearGradient id="grad" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#f4763e" stop-opacity=".21"/><stop offset="100%" stop-color="#f4763e" stop-opacity=".01"/></linearGradient></defs>
 <polygon points="${xy(0)[0]},200 ${pts} ${xy(a.length-1)[0]},200" fill="url(#grad)"/>
 <polyline points="${pts}" fill="none" stroke="#e36731" stroke-width="2.5" stroke-linejoin="round" vector-effect="non-scaling-stroke"/></svg>
 <i></i><output hidden></output></div><div class="axis">${axis.ticks(7).map(({x,label})=>
   `<span style="left:${.8+x*98}%">${label}</span>`).join('')}</div>`;
 const graph=$('.chart'), dot=$('.chart i'), tooltip=$('.chart output');
 let i=a.length-1;
 function mark(show){
   let [x,y]=xy(i);
   dot.style.left=x/10+'%';dot.style.top=y/2+'%';
   tooltip.hidden=!show;
   const date=Number.isFinite(axis.times[i])?new Date(axis.times[i]).toLocaleString('en-US',{
     month:'short',day:'numeric',year:'numeric',hour:'numeric',minute:'2-digit',second:'2-digit'
   }):'';
   tooltip.textContent=a[i].label+' · '+num(values[i])+(date?'\n'+date:'');
   tooltip.style.left=x/10+'%';
   tooltip.style.setProperty('--shift',-x/10+'%');
   tooltip.style.top=y/2+'%';
   graph.setAttribute('aria-valuenow',i);
   graph.setAttribute('aria-valuetext',tooltip.textContent);
 }
 graph.onpointerdown=graph.onpointermove=e=>{
   const box=graph.getBoundingClientRect();
   i=axis.nearest(((e.clientX-box.left)/box.width-.008)/.98);
   mark(true);
 };
 graph.onkeydown=e=>{
   if(e.key==='ArrowRight'||e.key==='ArrowLeft'){
    i=Math.max(0,Math.min(a.length-1,i+(e.key==='ArrowRight'?1:-1)));
    mark(true);
   }
 };
 graph.onpointerleave=graph.onblur=()=>{i=a.length-1;mark(false)};
 graph.onfocus=()=>mark(true);
 mark(false);
}

const options=(items,value)=>Object.entries(items).map(([k,v])=>`<option value="${esc(k)}" ${k===value?'selected':''}>${esc(v)}</option>`).join('');
const pagesBar=(n,pg,size)=>`<div class="pager row"><span>${n?num((pg-1)*size+1)+'–'+num(Math.min(pg*size,n)):'0'} of ${num(n)}</span>
 <button data-page="${pg-1}" ${pg===1?'disabled':''} aria-label="Previous page">←</button>
 <button data-page="${pg+1}" ${pg*size>=n?'disabled':''} aria-label="Next page">→</button></div>`;
const reserve=(i,t)=>site?site.claim(t):claimFor(t)?tag(claimFor(t).owner,'orange'):`<button data-claim="${i}">Claim</button>`;
const noData=`<section class="panel">This view requires the local index. Use Refresh with the original build reports present.</section>`;
function linker(params) {
 const types={'all':'All diagnostics','missing':'Unresolved','duplicates':'Duplicates','startup':'Startup blockers','single':'One compiled candidate'};
 main.innerHTML=title('Linker queue',`${latest.label} · ${num(s.scanned)} object inputs scanned. Mentions are linker diagnostics, not runtime calls.`)+
   (s.saved?noData:`<section class="panel">
    <div class="filters">
    <input id="query" type="search" aria-label="Find a symbol, address or file" placeholder="Search names, addresses, source files…" value="${esc(params.get('q'))}">
    <select id="group" aria-label="Diagnostic group">${options(types,params.get('group'))}</select>
    <select id="kind" aria-label="Mapping type">${options({'':'All mappings',...Object.fromEntries(Object.keys(s.kinds).map(k=>[k,k]))})}</select></div>
    ${params.get('path')?`<p>Only <code id="path">${esc(params.get('path'))}</code> · <a class="link" href="#linker">Clear file filter</a></p>`:''}
    <div id="results">Loading names…</div></section>`);
 if(!s.saved){
   let debounce;
   $('#query').oninput=()=>{clearTimeout(debounce);debounce=setTimeout(()=>runSearch(),180)};
   $('#group').onchange=$('#kind').onchange=()=>runSearch();
   runSearch();
 }
}
async function runSearch(pg=1){
 const id=++queryId;
 const params=new URLSearchParams({q:$('#query').value,group:$('#group').value,kind:$('#kind').value,page:pg,path:$('#path')?.textContent||''});
 let data;
 try{data=await api('tasks?'+params)}
 catch(e){
   if(id===queryId&&page==='linker')$('#results').innerHTML='<p>'+esc(e.message)+' · <button data-page="1">Retry</button></p>';
   return;
 }
 if(id!==queryId || page!=='linker') return;
 tasks=data.items;
 $('#results').innerHTML=`<div class="between listhead"><p>Sorted by single provider, startup, duplicate, then mentions</p>${pagesBar(data.total,pg,data.size)}</div>`+
 tasks.map((t,i)=>`<div class="entry">
   <details><summary><code>${esc(t.name)}</code><div class="row">${t.address?`<code>${t.address}</code>`:''}
    ${tag(t.duplicate?'Duplicate':t.kind,t.duplicate?'red':'')}${t.unique?tag('One candidate','green'):''}${t.startup?tag('Startup','orange'):''}${num(t.hits)} mentions</div></summary>
   <div class="detail"><h3>Alternative names · ${num(t.total)} mapped</h3>
   ${t.candidates.map(([name,providers])=>`<code>${esc(name)}</code><p>${providers.length?'Defined in '+esc(providers.join(', ')):'No verified provider in this scan'}</p>`).join('')||'<p>No alternative in the address map.</p>'}
   ${t.total?'<p>Showing up to eight names, preferring compiled candidates. An address match does not establish type, ownership or behavior.</p>':''}
   <h3>Diagnostic sources · ${num(t.files.length)}</h3>${t.files.map(f=>`<code>${site?site.source(f):esc(f)}</code>`).join('')||'Not mapped to a manifest unit.'}
   </div></details>${reserve(i,t)}</div>`).join('')+
   (tasks.length?'':'<p>No matching symbols. Try an address or clear the filters.</p>');
}
function libraries(){
 const m=s.modular, b=s.matrix;
 const group = (name,list)=>`<section class="panel library"><h2>${name} · ${list.length}</h2>
 ${list.map(p=>`<details><summary>${esc(p.name)}</summary>${p.files.map(path=>`<code>${esc(path)}</code>`).join('')}</details>`).join('')}</section>`;
 main.innerHTML=title('Libraries','These checks include whole libraries. A provider in a passing group has not necessarily been tested in isolation.')+
 `<section class="panel"><div class="between"><h2>Combined probes</h2>${tag(pc(m.source)+' · '+m.source)}</div>
 <div class="scroll"><table><thead><tr><th>Inputs</th><th>Unresolved</th><th>Duplicates</th><th>Result</th></tr></thead><tbody>
 ${[['Gamebryo base','base'],['Bethesda + Gamebryo','bethesda'],['Plus IO, HK and Scene','combined']].map(([n,k])=>`<tr><td>${n}</td><td>${num(m[k].missing)}</td><td>${num(m[k].duplicates)}</td><td>${m[k].missing||m[k].duplicates?tag('Blocked','orange'):m.confirmed&&k==='base'?tag('Linked','green'):tag('Unconfirmed')}</td></tr>`).join('')}
 </tbody></table></div></section>
 <section class="panel"><div class="between"><h2>Bethesda libraries</h2>${tag(pc(b.source)+' · '+b.source)}</div>
 <p>${num(b.combinations)} combinations · ${num(b.conflicts)} with duplicates · ${num(b.total.missing)} unresolved together. Counts below are per library.</p>
 <div class="scroll"><table><thead><tr><th>Library</th><th>Units</th><th>Unresolved</th><th>Duplicates</th><th>Supplies names to</th></tr></thead><tbody>
 ${b.modules.map(x=>`<tr><td><strong>${esc(x.name)}</strong></td><td>${num(x.units)}</td><td>${num(x.missing)}</td><td>${num(x.duplicates)}</td><td>${Object.entries(x.supplied).map(([k,v])=>esc(k)+' ('+num(v)+')').join(' · ')||'—'}</td></tr>`).join('')}
 </tbody></table></div></section><div class="grid pair">${group('Base providers',m.providers)}${group('With scene support',m.scene)}</div>`;
}
function laneTrend(){
 const a=s.history.filter(h=>h.audit);
 if(!a.length)return '';
 const values=a.map(h=>area===4?h.missing:h.audit[area]);
 const lo=Math.min(...values),span=Math.max(...values)-lo||1;
 const points=values.map((v,i)=>`${i*148/Math.max(1,values.length-1)},${34-(v-lo)*30/span}`).join(' ');
 const up=values.filter((n,i)=>i&&n>values[i-1]).length;
 return `<div id="laneTrend" class="between">
  <div><strong>${area===4?'Global unresolved names':Object.keys(s.categories)[area]+' signals'} · ${a[0].label} → ${a.at(-1).label}</strong>
   <p>${num(values[0])} → ${num(values.at(-1))} · ${up} increases · All modules${area===4?' · A name may affect several source files.':''}</p></div>
  <svg viewBox="0 0 150 38" aria-hidden="true"><polyline points="${points}" fill="none" stroke="#ce5927" stroke-width="2" stroke-linejoin="round"/></svg></div>`;
}
function contributors(a){
 const groups=new Map();
 for(const h of a){
   if(!h.author||!h.delta)continue;
   const row=groups.get(h.author)||{n:0,unresolved:0,duplicates:0};
   row.n++;
   row.unresolved+=h.delta.missing.removed.length-h.delta.missing.added.length;
   row.duplicates+=h.delta.duplicates.removed.length-h.delta.duplicates.added.length;
   groups.set(h.author,row);
 }
 return `<section class="panel"><h2>Contributions by Git author</h2>
  <p>Net reductions across measured checkpoint intervals. This attributes the interval to its ending commit, not to individual agents.</p>
  <div class="scroll"><table class="author"><thead><tr><th>Author</th><th>Intervals</th><th>Unresolved cleared</th><th>Duplicates cleared</th></tr></thead><tbody>
  ${[...groups].sort((a,b)=>b[1].unresolved-a[1].unresolved).map(([name,row])=>`<tr><td>${esc(name)}</td><td>${row.n}</td><td>${num(row.unresolved)}</td><td>${num(row.duplicates)}</td></tr>`).join('')}
  </tbody></table></div></section>`;
}
function audit(){
 const cats=Object.keys(s.categories);
 const modules=[...new Set(sources.map(t=>t.module))].sort();
 main.innerHTML=title('Source audit',`${num(s.files)} indexed files · Code patterns flag review work. They aren’t defect counts or scores.`)+
 `<div class="grid lanes">${cats.map((x,i)=>`<button class="panel" data-area="${i}">${x}<strong>${num(s.totals[i])}</strong></button>`).join('')}</div>
 <section class="panel"><div id="trend"></div><div class="filters"><input id="query" aria-label="Filter files" type="search" placeholder="Search source paths…">
 <select id="module" aria-label="Module">${options({'':'All modules',...Object.fromEntries(modules.map(k=>[k,k]))})}</select></div><div id="results"></div></section>`;
 $('#query').oninput=$('#module').onchange=()=>runAudit();
 runAudit();
}
function runAudit(pg=1){
 $('#trend').innerHTML=laneTrend();
 const q=$('#query').value.toLowerCase(), m=$('#module').value, cats=Object.keys(s.categories);
 document.querySelectorAll('[data-area]').forEach(b=>b.setAttribute('aria-pressed',Number(b.dataset.area)===area));
 const list=sources.filter(f=>f.counts[area]&&(!m||f.module===m)&&f.path.toLowerCase().includes(q))
     .sort((a,b)=>b.counts[area]-a.counts[area]||a.path.localeCompare(b.path));
 tasks=list.slice((pg-1)*25,pg*25);
 $('#results').innerHTML=`<div class="between listhead"><p>${esc(s.categories[cats[area]])} · highest first</p>${pagesBar(list.length,pg,25)}</div>`+
 tasks.map((f,i)=>`<div class="entry"><div><code>${site?site.source(f.path):esc(f.path)}</code><p>${esc(f.module)} · ${num(f.counts[area])} ${cats[area].toLowerCase()} signals
 ${f.counts[4]?link('linker?path='+encodeURIComponent(f.path),'See '+num(f.counts[4])+' names'):''}</p></div>${reserve(i,f)}</div>`).join('');
}

function historyPage(params=new URLSearchParams()){
 const a=[...s.history].reverse();
 const pending=s.recent.filter(c=>!a.some(h=>h.sha===c.sha));
 function detail(h){
   if(!h.delta) return h.coverageChange?'Coverage changed. Compare manually.':'No comparable pair of reports.';
   const all=Object.values(h.delta).some(d=>d.added.length);
   const prev=s.history[s.history.indexOf(h)-1];
   const trends=h.audit&&prev?.audit?h.audit.map((v,i)=>{
     const d=v-prev.audit[i];
     return tag(Object.keys(s.categories)[i]+' '+(d>0?'+':'')+num(d),d>0?'orange':d?'green':'');
   }).join(' '):'';
   return tag(all?'Review additions':'No new names',all?'red':'green')+
     `<p>${esc(h.author)} · Source changes: ${trends||'Not measured'}</p>`+
     Object.entries(h.delta).map(([k,d])=>`<h3>${metrics[k]} · ${num(h[k])} remaining</h3>
       ${d.added.map(v=>`<code class="bad">+ ${esc(v)}</code>`).join('')}
       ${d.removed.map(v=>`<code class="good">− ${esc(v)}</code>`).join('')||(!d.added.length?'Unchanged':'')}`).join('');
 }
 main.innerHTML=title('History','Exact symbol changes versus the preceding accepted Win32 checkpoint. The row badges count unresolved names only.')+
 `<section class="panel"><div class="between"><h2>Strict link timeline</h2>${tag(a.length+' checkpoints')}</div>
 <p>${a.filter(h=>h.delta).length} comparisons · ${a.filter(h=>h.delta&&Object.values(h.delta).some(d=>d.added.length)).length} with new names in at least one category</p>
 ${a.map(h=>`<details class="record" ${params.get('label')===h.label?'open':''}><summary><code>${h.label}</code><span>${esc(h.title||h.key)}</span>${change(h)}</summary>
 <div class="detail"><p>${esc(h.sha||'No Git mapping')} · ${h.date?when(h.date):'No timestamp'}</p>
 <p>${esc(h.key)}/strict-x86 · ${num(h.inputs)} primary inputs · ${num(h.overlays)} overlays</p>
 ${detail(h)}</div></details>`).join('')}</section>
 ${contributors(a)}
 <section ${site?'hidden':''} class="panel"><h2>Without a matching checkpoint</h2><p>${pending.length} of the last ${s.recent.length} first-parent commits have no measured link in this timeline.</p>
 ${pending.map(c=>`<div class="entry"><code>${esc(c.sha.slice(0,8))}</code>${esc(c.title)}${tag('Unmeasured')}</div>`).join('')}</section>`;
}
function taskBoard(){
 if(site)return site.tasks();
 const rows=items=>items.map(t=>`<div class="entry">
 <div><strong>#${t.id} · ${esc(t.task)}</strong><p>${esc(t.owner)} · ${t.status==='active'?'expires '+when(t.expires*1000):esc(t.status)+' '+when(t.updated*1000)}</p>
 ${[t.path,t.address,t.symbol].filter(Boolean).map(v=>`<code>${esc(v)}</code>`).join('')}</div>
 ${t.status==='active'?`<div class="buttons">${['Renew','Release','Done'].map(v=>`<button data-action="${v.toLowerCase()}" data-id="${t.id}">${v}</button>`).join('')}</div>`:''}</div>`).join('');
 main.innerHTML=title('Task board','Local claims coordinate agents and contributors across Git worktrees. Marking work done does not count as a link fix.',
   '<button class="primary" data-claim="">+ Claim task</button>')+
 `<section class="panel"><h2>In progress · ${active().length}</h2>${rows(active())||'<p>No active claims. Pick a symbol in the linker queue or a file in the source audit.</p>'}</section>
 <section class="panel"><h2>Recent activity</h2>${rows(s.claims.filter(c=>c.status!=='active'))||'<p>Completed, released and expired claims will appear here.</p>'}</section>`;
}
function openClaim(index){
 const t=index===''?{}:tasks[index];
 const form=$('#claim form');
 const fields={owner:localStorage.portboardOwner||'',task:t.path?'Review '+Object.keys(s.categories)[area]:t.name?'Verify '+t.kind.toLowerCase():'',symbol:t.name,address:t.address,path:t.path};
 for(let [key,value] of Object.entries(fields))form.elements[key].value=value||'';
 $('#claim .bad').textContent='';
 $('#claim').showModal();
}
$('#claim form').onsubmit=async e=>{
 e.preventDefault();
 const data=Object.fromEntries(new FormData(e.target));
 try{
    s.claims=await api('claim',data);
    localStorage.portboardOwner=data.owner.trim();
    $('#claim').close();location.hash='tasks';render();
 }catch(err){$('#claim .bad').textContent=err.message}
};

async function render(){
 if(!s)return;
 const [target,query]=location.hash.slice(1).split('?');
 page=Object.hasOwn(pages,target)?target:'overview';
 const params=new URLSearchParams(query);
 chrome();
 window.scrollTo(0,0);
 if(page==='audit'){
    if(s.saved){main.innerHTML=noData;return}
    main.innerHTML='<p>Reading source audit…</p>';
    sources??=await api('sources');
    if(page==='audit')audit();
 }else ({overview,linker,libraries,activity:historyPage,tasks:taskBoard})[page](params);
}
document.addEventListener('click',async e=>{
 const b=e.target.closest('button'); if(!b)return;
 const d=b.dataset;
 try{
    if(b.id==='refresh'&&!site){
       b.disabled=true;
       await api('refresh',{});
       await sync();
    }else if(d.metric){metric=d.metric;chart()}
    else if(d.area){area=Number(d.area);runAudit()}
    else if(d.page){(page==='audit'?runAudit:runSearch)(Number(d.page));window.scrollTo(0,0)}
    else if('claim' in d)openClaim(d.claim);
    else if('close' in d)$('#claim').close();
    else if(d.action){
       const id=Number(d.id);
       let owner=localStorage.portboardOwner;
       if(active().find(c=>c.id===id)?.owner!==owner)owner=prompt('Enter the owner name to confirm this change');
       if(!owner)return;
       s.claims=await api(d.action,{id,owner});
       chrome();taskBoard();
    }
 }catch(err){toast(err.message)}
});
window.addEventListener('hashchange',render);
window.addEventListener('unhandledrejection',e=>toast(e.reason.message));
sync(true);
