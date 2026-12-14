"use strict";
const el = id => document.getElementById(id);
const canvas = el('grid'), ctx = canvas.getContext('2d');
const blue = '#174fce', red = '#e23644';
const tilted = [[3,6],[4,5],[7,5],[10,6],[14,8],[16,11],[16,13],[14,14],[11,14],[7,12],[4,9]];
let engine, fitting = false, shape, dragId, bounds, message;
const fixed = n => n == null ? '—' : n.toFixed(2);

function plot(x,y,a,b,angle,color,width) {
  ctx.beginPath();
  ctx.ellipse(x+1,y+1,a,b,angle,0,2*Math.PI);
  ctx.lineWidth=width;
  ctx.strokeStyle=color;
  ctx.stroke();
}

function render() {
  ctx.setTransform(canvas.width/21,0,0,canvas.height/21,0,0);
  ctx.clearRect(0,0,21,21);
  let count=0;
  for(let i=0;i<400;i++){
    const on=engine._marked(i);
    if(on) count++;
    ctx.beginPath();
    ctx.arc(1+i%20,1+Math.floor(i/20),on ? .202 : .135,0,2*Math.PI);
    ctx.fillStyle=on?blue:'#b1bed0';
    ctx.fill();
  }
  if(shape){
    plot(...shape.slice(0,5),blue,.124);
    if(bounds && count){
      for(const radius of bounds) plot(shape[0],shape[1],radius,radius,0,red,.059);
    }
  }
  const data = fitting
    ? [['Selected points',count], ...(shape?.[5] === 'oval'
      ? [['Major semi-axis',fixed(shape[2])],['Minor semi-axis',fixed(shape[3])]]
      : [['Circle radius',fixed(shape?.[2])]])]
    : [['Original radius',fixed(shape?.[2])],['Inner radius',fixed(bounds?.[0])],
       ['Outer radius',fixed(bounds?.[1])],['Highlighted points',count]];
  el('measure').replaceChildren(...data.map(([key,value])=>{
    const row=document.createElement('div');
    for(const [tag,text] of [['dt',key],['dd',value]]){
      const cell=document.createElement(tag);
      cell.textContent=text;
      row.append(cell);
    }
    return row;
  }));
  el('notice').textContent=message;
}

function reset(){
  engine._resetGrid();
  dragId=bounds=shape=null;
  message=fitting?'Select at least 3 points for a circle.':'Drag anywhere on the grid to start.';
}
function raster(x,y,r){
  if(!r) return clearGrid();
  shape=[x,y,r,r,0];
  engine._drawRaster(x,y,r);
  bounds=[engine._valueAt(0),engine._valueAt(1)];
  if(!bounds[1] && !Array.from({length:400},(_,i)=>engine._marked(i)).some(Boolean)) bounds=null;
  message=bounds?'Circle rasterized':'The circumference is outside the grid.';
  render();
}
function solve(oval){
  if(!engine._calculateFit(oval?1:0)){
    shape=null;
    message=oval?'Select at least 5 points spread around an ellipse.':'Select at least 3 points that are not on one line.';
  } else {
    shape=[0,1,2,3,4].map(i=>engine._valueAt(i));
    if(oval) shape.push('oval');
    message=oval?'Fitted ellipse':'Fitted circle';
  }
  render();
}
function example(){
  reset();
  if(!fitting) return raster(9.22,9.8,6.48);
  for(const [x,y] of tilted) engine._togglePoint(x+20*y);
  solve(true);
}
function clearGrid(){reset(); render();}
function mode(fit){
  if(fitting===fit) return;
  fitting=fit;
  el('fit').setAttribute('aria-pressed',fit);
  el('draw').setAttribute('aria-pressed',!fit);
  el('actions').hidden=!fit;
  el('title').textContent=fit?'Curve fitting':'Circle rasterization';
  el('help').textContent=fit?'Click dots to select or deselect them. Fit a circle with at least 3 points, or an ellipse with at least 5.':'Drag from any center to the edge of your circle. Release to highlight the nearest grid points.';
  el('line').textContent=fit?'Fitted curve':'Original circle';
  el('bounds').hidden=fit;
  el('sample').textContent=fit?'Load ellipse example':'Load example';
  clearGrid();
}
function position(e){
  const box=canvas.getBoundingClientRect();
  return [(e.clientX-box.left)*21/box.width-1,(e.clientY-box.top)*21/box.height-1];
}
function start(e){
  if(!e.isPrimary || e.button!==0) return;
  const [x,y]=position(e);
  if(fitting){
    const a=Math.round(x), b=Math.round(y);
    if(a<0||b<0||a>19||b>19||Math.hypot(x-a,y-b)>.4) return;
    engine._togglePoint(a+20*b);
    shape=null;
    message='Choose a fit or select more dots.';
  } else {
    reset();
    dragId=e.pointerId;
    canvas.setPointerCapture(dragId);
    shape=[x,y,0,0,0];
    message='Release to highlight points.';
  }
  render();
}
function drag(e){
  if(e.pointerId!==dragId) return;
  const [x,y]=position(e), [cx,cy]=shape;
  const radius=Math.hypot(x-cx,y-cy);
  if(e.type==='pointerup'){
    dragId=null;
    return raster(cx,cy,radius);
  }
  shape=[cx,cy,radius,radius,0];
  render();
}
async function init(){
  engine=await Geometry();
  el('draw').onclick=()=>mode(false);
  el('fit').onclick=()=>mode(true);
  el('circle').onclick=()=>solve(false);
  el('ellipse').onclick=()=>solve(true);
  el('clear').onclick=clearGrid;
  el('sample').onclick=example;
  canvas.onpointerdown=start;
  canvas.onpointermove=canvas.onpointerup=drag;
  canvas.onpointercancel=e=>{if(e.pointerId===dragId) clearGrid();};
  document.addEventListener('keydown',e=>{
    if(e.ctrlKey||e.metaKey||e.altKey||e.repeat) return;
    const key=e.key.toLowerCase();
    if(key==='c') clearGrid();
    if(fitting && (key==='g'||key==='e')) solve(key==='e');
  });
  example();
}
init().catch(()=>{el('notice').textContent='Could not load WebAssembly. Please reload the page.';});
