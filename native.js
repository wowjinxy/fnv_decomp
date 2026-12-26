'use strict';
const NativePortboard = (() => {
  const commit='5d43803067d5ee0d66780563602443acf33518f9';
  const publishedCommit=commit;
  const repo='https://github.com/wowjinxy/fnv_decomp';
  const expected={
    x86:{"commit":"5d43803067d5ee0d66780563602443acf33518f9","rows":120942,"unresolved":120375,"unresolved_occurrences":155728,"duplicates":567,"duplicate_occurrences":1025,"startup_unresolved":1431,"startup_duplicates":16},
    x64:{"commit":"e9636df5adcdb8de141bfeafe1528622df506a7b","rows":123549,"unresolved":122954,"unresolved_occurrences":159303,"duplicates":595,"duplicate_occurrences":1095,"startup_unresolved":1459,"startup_duplicates":16}
  };
  const count=n=>n.toLocaleString('en-US');
  const archival=hash=>/^#(?:overview|linker|libraries|audit|activity|tasks)(?:\?|$)/.test(hash);
  const validPath=p=>typeof p==='string'&&/^(?:src|include|tools)\//.test(p)&&!/[\\:\x00-\x1f]/.test(p)&&
    p.split('/').every(part=>part&&part!=='.'&&part!=='..');
  function checkMeta(meta,arch){
    const target=meta?.targets?.[arch], spec=expected[arch];
    if(!spec||meta?.format!==1||meta.branch!=='fix/myptr-replace-1226'||meta.commit!==commit||meta.published_commit!==publishedCommit||
       !target||typeof target.file!=='string'||typeof target.sha256!=='string'||
       !/^[a-f0-9]{64}$/.test(target.sha256)||
       target.file!=='native-'+arch+'-'+target.sha256.slice(0,16)+'.bin'||
       !Number.isSafeInteger(target.bytes)||target.bytes<=0||
       Object.keys(spec).some(key=>target[key]!==spec[key]))
      throw Error('Index metadata does not match this published checkpoint.');
    return target;
  }
  function checkRows(rows,spec){
    if(!Array.isArray(rows)||rows.length!==spec.rows)throw Error('Index row count mismatch.');
    let prev=null;
    const totals={rows:0,unresolved:0,unresolved_occurrences:0,duplicates:0,duplicate_occurrences:0,startup_unresolved:0,startup_duplicates:0};
    for(const row of rows){
      if(!Array.isArray(row)||row.length!==5)throw Error('Unexpected index row schema.');
      const [name,kind,hits,startup,paths]=row;
      if(typeof name!=='string'||!name||/[\x00-\x1f]/.test(name)||
        (prev!==null&&name<=prev)||!['unresolved','duplicate'].includes(kind)||
        !Number.isSafeInteger(hits)||hits<=0||typeof startup!=='boolean'||
        !Array.isArray(paths)||paths.some(p=>!validPath(p))||new Set(paths).size!==paths.length)
        throw Error('Malformed or repeated index row.');
      prev=name; ++totals.rows;
      const k=kind==='duplicate'?'duplicates':'unresolved';
      ++totals[k];
      totals[kind+'_occurrences']+=hits;
      if(startup)++totals['startup_'+k];
    }
    if(Object.keys(totals).some(key=>totals[key]!==spec[key]))throw Error('Diagnostic totals do not match the accepted link.');
    return rows;
  }
  function selectRows(rows,term,group){
    const q=term.trim().toLowerCase();
    return rows.filter(([name,kind,,startup,paths])=>(group==='all'||group===kind||group==='startup'&&startup)&&
      (!q||name.toLowerCase().includes(q)||paths.some(p=>p.toLowerCase().includes(q))));
  }
  async function download(meta,arch){
    const spec=checkMeta(meta,arch);
    if(!globalThis.DecompressionStream||!globalThis.crypto?.subtle)throw Error('A current browser with secure gzip and checksum support is required.');
    const response=await fetch('./'+spec.file);
    if(!response.ok)throw Error('Could not load the current diagnostic file.');
    const bytes=await response.arrayBuffer();
    if(bytes.byteLength!==spec.bytes)throw Error('Compressed index size mismatch.');
    const hash=[...new Uint8Array(await crypto.subtle.digest('SHA-256',bytes))].map(v=>v.toString(16).padStart(2,'0')).join('');
    if(hash!==spec.sha256)throw Error('Compressed index checksum mismatch.');
    const rows=await new Response(new Blob([bytes]).stream().pipeThrough(new DecompressionStream('gzip'))).json();
    return checkRows(rows,spec);
  }
  // Git can report branch movement, never infer results for an unmeasured build.
  async function compareSource(){
    const note=document.querySelector('#notices .public-intro span');
    const branch=document.querySelector('#branch code')?.textContent.trim();
    if(!note||branch!=='fix/myptr-replace-1226')return;
    const range=commit+'...'+branch;
    const link=document.createElement('a');
    link.className='link';
    link.href=repo+'/compare/'+range;
    link.textContent='Compare with latest code ↗';
    note.append(' ',link);
    try{
      const response=await fetch('https://api.github.com/repos/wowjinxy/fnv_decomp/compare/'+range+'?per_page=1',
        {credentials:'omit',referrerPolicy:'no-referrer',signal:AbortSignal.timeout(8000)});
      if(!response.ok)return;
      const data=await response.json();
      if(data.base_commit?.sha!==commit)return;
      if(data.status==='identical'&&data.ahead_by===0){
        link.textContent='Measured commit matches GitHub ↗';
      }else if(data.status==='ahead'&&Number.isSafeInteger(data.ahead_by)&&data.ahead_by>0){
        link.textContent=data.ahead_by+' newer commit'+(data.ahead_by===1?'':'s')+
          ' on GitHub · counts still reflect '+commit.slice(0,8)+' ↗';
      }
    }catch{
      // Offline, rate limited or unavailable: keep the ordinary comparison link.
    }
  }
  function start(){
    const route=()=>{if(archival(location.hash)){location.replace('./legacy.html'+location.hash);return true}return false};
    if(route())return;
    compareSource();
    addEventListener('hashchange',route);
    const $=id=>document.getElementById(id);
    const arch=$('native-arch'),load=$('native-load'),query=$('native-query'),group=$('native-group');
    const status=$('native-status'),total=$('native-total'),results=$('native-results');
    const prev=$('native-prev'),next=$('native-next');
    if(!arch||!load||!query||!group||!status||!total||!results||!prev||!next)return;
    const pageSize=25;
    const cache=new Map();
    let generation=0, rows=null, matches=[], page=1, debounce;
    const create=(tag,text)=>{const e=document.createElement(tag);if(text!==undefined)e.textContent=text;return e};
    function clear(){
      rows=null; matches=[]; page=1; results.replaceChildren();total.textContent='';
      query.disabled=group.disabled=prev.disabled=next.disabled=true;
    }
    function draw(){
      const begin=(page-1)*pageSize, end=Math.min(begin+pageSize,matches.length);
      total.textContent=matches.length?count(begin+1)+'–'+count(end)+' of '+count(matches.length):'0 matching diagnostics';
      prev.disabled=page===1;next.disabled=end>=matches.length;
      const fragment=document.createDocumentFragment();
      for(const [name,kind,hits,startup,paths] of matches.slice(begin,end)){
        const entry=create('div');entry.className='entry';
        const content=create('details'),summary=create('summary'),key=create('code',name);
        const tags=create('div');tags.className='row';
        const kindTag=create('span',kind==='duplicate'?'Duplicate':'Unresolved');kindTag.className='pill '+(kind==='duplicate'?'red':'');
        tags.append(kindTag,create('span',count(hits)+' diagnostic occurrence'+(hits===1?'':'s')));
        if(startup){const t=create('span','Depth-six startup');t.className='pill orange';tags.append(t)}
        summary.append(key,tags);content.append(summary);
        const detail=create('div');detail.className='detail';
        detail.append(create('h3','Mapped diagnostic source participants'));
        if(!paths.length)detail.append(create('p','No publishable tracked source path in this diagnostic.'));
        for(const p of paths){
          const link=create('a',p);link.className='file';link.href=repo+'/blob/'+expected[arch.value].commit+'/'+p.split('/').map(encodeURIComponent).join('/');
          link.target='_blank';link.rel='noopener noreferrer';
          const line=create('code');line.append(link);detail.append(line);
        }
        content.append(detail);entry.append(content);fragment.append(entry);
      }
      if(!matches.length)fragment.append(create('p','No matching symbols or source paths.'));
      results.replaceChildren(fragment);
    }
    function search(){
      if(!rows)return;
      matches=selectRows(rows,query.value,group.value);page=1;draw();
    }
    async function open(){
      const ticket=++generation, selected=arch.value;
      clear();load.disabled=true;status.textContent='Loading and checking '+selected+' diagnostics…';
      try{
        let data=cache.get(selected);
        if(!data){
          const response=await fetch('./native-index.json?v='+publishedCommit,{cache:'no-cache'});
          if(!response.ok)throw Error('Current diagnostic index is not available yet.');
          data=await download(await response.json(),selected);
          cache.set(selected,data);
        }
        if(ticket!==generation)return;
        rows=data;query.disabled=group.disabled=false;
        status.textContent=selected+' · '+count(data.length)+' exact diagnostic names at '+expected[selected].commit.slice(0,8)+'.';
        search();
      }catch(e){
        if(ticket!==generation)return;
        clear();status.textContent=e.message+' The separate Win32 integration workstream snapshot remains available.';
      }finally{if(ticket===generation)load.disabled=false}
    }
    load.addEventListener('click',open);
    arch.addEventListener('change',()=>{++generation;clear();load.disabled=false;status.textContent='Load the '+arch.value+' current index.'});
    query.addEventListener('input',()=>{clearTimeout(debounce);debounce=setTimeout(search,160)});
    group.addEventListener('change',search);
    prev.addEventListener('click',()=>{if(page>1){--page;draw()}});
    next.addEventListener('click',()=>{if(page*pageSize<matches.length){++page;draw()}});
  }
  return {archival,validPath,checkMeta,checkRows,selectRows,download,start};
})();
NativePortboard.start();
