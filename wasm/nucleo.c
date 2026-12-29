// Bucles pesados del escáner en WebAssembly (SIMD). Se compila con compilar.sh
#include <wasm_simd128.h>
#define EX(n) __attribute__((export_name(#n)))
typedef unsigned char u8; typedef unsigned long usize;
extern u8 __heap_base; static usize top;
EX(inicio) void inicio(void){ top=((usize)&__heap_base+15)&~15ul; }
EX(reservar) usize reservar(usize n){ usize p=top; top=(top+n+15)&~15ul; usize need=(top+65535)>>16, cur=__builtin_wasm_memory_size(0); if(need>cur && __builtin_wasm_memory_grow(0,need-cur)==(usize)-1) return 0; return p; }
static inline float minf(float a,float b){return a<b?a:b;} static inline float maxf(float a,float b){return a>b?a:b;}
static inline v128_t px(const u8*p){ return wasm_f32x4_convert_i32x4(wasm_u32x4_extend_low_u16x8(wasm_u16x8_extend_low_u8x16(wasm_v128_load32_zero(p)))); }
static inline v128_t fila(const u8*q,v128_t a,v128_t b,v128_t c,v128_t d){ return wasm_f32x4_add(wasm_f32x4_add(wasm_f32x4_mul(px(q),a),wasm_f32x4_mul(px(q+4),b)),wasm_f32x4_add(wasm_f32x4_mul(px(q+8),c),wasm_f32x4_mul(px(q+12),d))); }
static inline void cub(float*w,float f){ float f2=f*f,f3=f2*f; w[0]=-.5f*f+f2-.5f*f3; w[1]=1-2.5f*f2+1.5f*f3; w[2]=.5f*f+2*f2-1.5f*f3; w[3]=-.5f*f2+.5f*f3; }
static inline void pon(u8*o,v128_t v){ v128_t i=wasm_i32x4_trunc_sat_f32x4(wasm_f32x4_nearest(v)); i=wasm_i16x8_narrow_i32x4(i,i); i=wasm_u8x16_narrow_i16x8(i,i); wasm_v128_store32_lane(o,i,0); o[3]=255; }
EX(muestrear) void muestrear(const u8*sd,int sw,int sh,const float*U,const float*V,const u8*O,int gw,int W,int H,int st,int cubic,int fr,int fg,int fb,u8*o){
  // por bloques de 64x64: con la foto de lado, ir fila a fila obliga a leer la memoria a saltos
  u8*o0=o; for(int by=0;by<H;by+=64) for(int bx=0;bx<W;bx+=64) for(int y=by;y<by+64&&y<H;y++){ int gy=y/st; float fy=(float)(y-gy*st)/st; o=o0+((usize)y*W+bx)*4;
    for(int x=bx;x<bx+64&&x<W;x++,o+=4){ int gx=x/st,i=gy*gw+gx; if(O[i]|O[i+1]|O[i+gw]){o[0]=fr;o[1]=fg;o[2]=fb;o[3]=255;continue;}
      float fx=(float)(x-gx*st)/st;
      float u=(U[i]*(1-fx)+U[i+1]*fx)*(1-fy)+(U[i+gw]*(1-fx)+U[i+gw+1]*fx)*fy, v=(V[i]*(1-fx)+V[i+1]*fx)*(1-fy)+(V[i+gw]*(1-fx)+V[i+gw+1]*fx)*fy;
      u=minf(sw-2.001f,maxf(1,u)); v=minf(sh-2.001f,maxf(1,v)); int x0=(int)u,y0=(int)v; float ax=u-x0,ay=v-y0;
      if(cubic&&x0+2<sw&&y0+2<sh){ float wx[4],wy[4]; cub(wx,ax); cub(wy,ay); v128_t a=wasm_f32x4_splat(wx[0]),b=wasm_f32x4_splat(wx[1]),c=wasm_f32x4_splat(wx[2]),d=wasm_f32x4_splat(wx[3]),s=wasm_f32x4_splat(0);
        const u8*q=sd+((usize)(y0-1)*sw+x0-1)*4; for(int j=0;j<4;j++,q+=sw*4) s=wasm_f32x4_add(s,wasm_f32x4_mul(fila(q,a,b,c,d),wasm_f32x4_splat(wy[j]))); pon(o,s); }
      else { const u8*q=sd+((usize)y0*sw+x0)*4,*z=q+sw*4; v128_t a=wasm_f32x4_splat(1-ax),b=wasm_f32x4_splat(ax);
        v128_t t=wasm_f32x4_add(wasm_f32x4_mul(px(q),a),wasm_f32x4_mul(px(q+4),b)),w=wasm_f32x4_add(wasm_f32x4_mul(px(z),a),wasm_f32x4_mul(px(z+4),b)); pon(o,wasm_f32x4_add(wasm_f32x4_mul(t,wasm_f32x4_splat(1-ay)),wasm_f32x4_mul(w,wasm_f32x4_splat(ay)))); }
    } } }
// media en ventana cuadrada de radio r, con los mismos bordes que la versión en JavaScript; t: w*h, suma: w floats
EX(difuminar) void difuminar(const float*a,float*o,float*t,float*suma,int w,int h,int r){
  for(int y=0;y<h;y++){ const float*p=a+(usize)y*w; float*q=t+(usize)y*w; float s=0; int n=0;
    for(int x=-r;x<w;x++){ if(x+r<w){s+=p[x+r];n++;} if(x-r-1>=0){s-=p[x-r-1];n--;} if(x>=0) q[x]=s/n; } }
  for(int x=0;x<w;x++) suma[x]=0; int n=0;
  for(int y=-r;y<h;y++){ if(y+r<h){ const float*p=t+(usize)(y+r)*w; for(int x=0;x<w;x++) suma[x]+=p[x]; n++; } if(y-r-1>=0){ const float*p=t+(usize)(y-r-1)*w; for(int x=0;x<w;x++) suma[x]-=p[x]; n--; }
    if(y>=0){ float k=1.f/n,*q=o+(usize)y*w; for(int x=0;x<w;x++) q[x]=suma[x]*k; } } }
// foto / luz del papel -> n (RGBA normalizado) y G (gris)
EX(normalizar) void normalizar(const u8*d,int W,int H,const float*bg,int B,int bw,int bh,u8*n,float*G){ // bg: rejilla de 4 floats por celda
  for(int y=0;y<H;y++){ float gy=minf(bh-1,maxf(0,(y+.5f)/B-.5f)); int y0=(int)gy,y1=y0+1<bh?y0+1:bh-1; float fy=gy-y0; v128_t vy=wasm_f32x4_splat(fy),uy=wasm_f32x4_splat(1-fy); const float*r0=bg+(usize)y0*bw*4,*r1=bg+(usize)y1*bw*4;
    for(int x=0;x<W;x++,d+=4,n+=4,G++){ float gx=minf(bw-1,maxf(0,(x+.5f)/B-.5f)); int x0=(int)gx,x1=x0+1<bw?x0+1:bw-1; float fx=gx-x0; v128_t vx=wasm_f32x4_splat(fx),ux=wasm_f32x4_splat(1-fx);
      v128_t b=wasm_f32x4_add(wasm_f32x4_mul(wasm_f32x4_add(wasm_f32x4_mul(wasm_v128_load(r0+x0*4),ux),wasm_f32x4_mul(wasm_v128_load(r0+x1*4),vx)),uy),wasm_f32x4_mul(wasm_f32x4_add(wasm_f32x4_mul(wasm_v128_load(r1+x0*4),ux),wasm_f32x4_mul(wasm_v128_load(r1+x1*4),vx)),vy));
      pon(n,wasm_f32x4_div(wasm_f32x4_mul(px(d),wasm_f32x4_splat(250)),wasm_f32x4_max(b,wasm_f32x4_splat(8)))); *G=n[0]*.299f+n[1]*.587f+n[2]*.114f; } } }
EX(enfocar) void enfocar(const float*S0,const float*bl,float*S,int N,float k){ for(int i=0;i<N;i++) S[i]=S0[i]+k*(S0[i]-bl[i]); }
EX(celdas) void celdas(const u8*d,int W,int H,int B,int bw,float*L,float*m){ // máximo de luz por celda y su color
  for(int y=0;y<H;y++){ int by=y/B*bw; for(int x=0;x<W;x++,d+=4){ int i=by+x/B; float l=d[0]*.299f+d[1]*.587f+d[2]*.114f; if(l>L[i]){L[i]=l;m[i*4]=d[0];m[i*4+1]=d[1];m[i*4+2]=d[2];} } } }
// máximo (signo 1) o mínimo (signo -1) en una ventana cuadrada de radio R; o y t: w*h floats
EX(ventana) void ventana(const float*a,float*o,float*t,int w,int h,int R,int signo){
  for(int y=0;y<h;y++){ const float*p=a+(usize)y*w; float*q=t+(usize)y*w; for(int x=0;x<w;x++) q[x]=p[x];
    for(int z=1;z<=R;z++){ if(signo>0){ for(int x=z;x<w;x++) q[x]=maxf(q[x],p[x-z]); for(int x=0;x<w-z;x++) q[x]=maxf(q[x],p[x+z]); } else { for(int x=z;x<w;x++) q[x]=minf(q[x],p[x-z]); for(int x=0;x<w-z;x++) q[x]=minf(q[x],p[x+z]); } } }
  for(int y=0;y<h;y++){ float*q=o+(usize)y*w; const float*c=t+(usize)y*w; for(int x=0;x<w;x++) q[x]=c[x];
    for(int z=y-R<0?0:y-R;z<=y+R&&z<h;z++){ const float*p=t+(usize)z*w; if(signo>0) for(int x=0;x<w;x++) q[x]=maxf(q[x],p[x]); else for(int x=0;x<w;x++) q[x]=minf(q[x],p[x]); } } }
EX(margenes) void margenes(const float*S,int W,int H,int B,int gw,float*lo,float*up,float*av){ // mínimo, máximo y suma por celda
  for(int y=0;y<H;y++){ int by=y/B*gw; for(int x=0;x<W;x++,S++){ int j=by+x/B; float v=*S; if(v<lo[j])lo[j]=v; if(v>up[j])up[j]=v; av[j]+=v; } } }
EX(memset) void*memset(void*p,int c,usize n){u8*q=p;while(n--)*q++=c;return p;}
