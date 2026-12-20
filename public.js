'use strict';
// Loaded only in the GitHub Pages export. No local API or stored identities.
const PortboardSite = (() => {
 const repo='https://github.com/wowjinxy/fnv_decomp';
 const branch='win32/gamebryo-integration-20261219';
 const issues=repo+'/issues';
 const link=(url,text,style='link')=>`<a class="${style}" target="_blank" rel="noopener noreferrer" href="${esc(url)}">${esc(text)} ↗</a>`;
 const source=path=>link(repo+'/blob/'+latest.sha+'/'+path.split('/').map(encodeURIComponent).join('/'),path,'file');
 const read=async (name,binary=false)=>{
   const res=await fetch('./'+name);
   if(!res.ok)throw Error('Could not load '+name+' ('+res.status+'). Reload the page.');
   if(!binary)return res.json();
   if(!window.DecompressionStream)throw Error('Use a current browser to unpack the linker index.');
   return new Response(res.body.pipeThrough(new DecompressionStream('gzip'))).json();
 };
 let catalog, names;
 function files(){
   return catalog??=read(s.publicFiles).catch(e=>{catalog=null;throw e});
 }
 async function unpack(){
   const [src,items]=await Promise.all([files(),read(s.publicNames,true)]);
   return items.map(([name,kind,address,flags,hits,ids,candidates,total])=>{
     const files=ids.map(i=>src[i].path);
     const search=[name,address,...files,...candidates.map(c=>c[0])].join(' ').toLowerCase();
     return {name,kind,address,unique:!!(flags&1),startup:!!(flags&2),duplicate:!!(flags&4),
             hits,files,candidates,total,search};
   });
 }
 async function api(route){
   if(route==='state'){
     const data=await read('checkpoint.json');
     return {...data,claims:[],current:data.head,recent:[]};
   }
   if(route==='sources')return files();
   if(!route.startsWith('tasks?'))throw Error('The public dashboard is read-only.');
   const params=new URLSearchParams(route.slice(6));
   const page=Number(params.get('page')),size=25;
   const group=params.get('group'),kind=params.get('kind'),path=params.get('path');
   const term=params.get('q').trim().toLowerCase();
   const list=await (names??=unpack().catch(e=>{names=null;throw e}));
   const matches=list.filter(t=>(!term||t.search.includes(term))&&(!kind||kind===t.kind)&&
     (!path||t.files.includes(path))&&(group==='all'||group==='startup'&&t.startup||
     group==='single'&&t.unique||group==='missing'&&!t.duplicate||group==='duplicates'&&t.duplicate));
   return {size,page,total:matches.length,items:matches.slice((page-1)*size,page*size)};
 }

 function claim(t){
   const key=t.path||t.address||t.name;
   const title='[Claim] '+key.slice(0,130);
   const scope=t.path?'Source audit: '+Object.keys(s.categories)[area]:t.duplicate?'Duplicate':'Unresolved';
   const body=['Win32 '+latest.label+' · '+scope,'','claim: '+key.slice(0,320),
      t.name?'Symbol: '+t.name.slice(0,320):'',
      'Target branch: '+branch,'','Plan: ','How I will verify it: '].join('\n');
   const existing=issues+'?q='+encodeURIComponent('is:issue is:open "'+key.slice(0,120)+'"');
   const draft=issues+'/new?'+new URLSearchParams({title,body});
   return `<div class="public-claim">${link(existing,'Check issues')}${link(draft,'Claim on GitHub')}</div>`;
 }
 function chrome(){
   $('#branch').innerHTML=`<div>${ico('branch')} Win32 branch</div><code>${esc(branch)}</code><div class="hash">${esc(latest.sha.slice(0,8))}</div>`;
   $('#sync').textContent='Snapshot · '+latest.label+' · '+when(s.generated);
   $('#refresh').outerHTML=`<a id="refresh" class="link" href="${repo}/tree/${branch}">GitHub ↗</a>`;
   $('#notices').innerHTML=page==='overview'?
     `<div class="public-intro"><span><b>Help with the Win32 port.</b> Pick a source file or a linker name, then coordinate on GitHub.</span><a href="#tasks" class="link">How to contribute →</a></div>`:'';
 }
 function tasks(){
   main.innerHTML=title('Contribute to the Win32 port','GitHub Issues is the shared task board. This snapshot does not reserve work or show live assignments.',link(issues,'Open GitHub Issues'))+
     `<section class="panel steps">
       <h2>1. Pick a small task</h2><p>Start with a file in the <a class="link" href="#audit">source audit</a> or a symbol in the <a class="link" href="#linker?group=single">linker queue</a>. Verify types, ownership and behavior before proposing a rename.</p>
       <h2>2. Check for an existing claim</h2><p>Use <b>Check issues</b> on the row. If nobody has claimed it, choose <b>Claim on GitHub</b>, describe your plan and submit the issue. If there’s already an issue, comment there instead.</p>
       <h2>3. Send a focused pull request</h2><p>Fork ${link(repo+'/tree/'+branch,'the Win32 branch')}. Target <code>${branch}</code> on <code>wowjinxy/fnv_decomp</code>, not main or the upstream repository. Reference the issue and include before/after results or list what remains untested.</p>
       <p>Keep game binaries, assets, logs with local paths and saves out of submissions. Do not mask link errors with stubs or forced resolution.</p>
       <p>${link(repo+'/blob/'+branch+'/WIN32_LINK_PROGRESS.md','Read the latest evidence')}</p>
     </section>`;
 }
 return {api,chrome,claim,source,tasks};
})();
