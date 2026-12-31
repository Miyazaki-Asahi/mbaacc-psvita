/* Straight ARGB reader tiles, 112 x 156. Keep the native-size path exact.
 * For a smaller destination the overlap lengths are in units of 1/w, 1/h
 * of a source texel. Each footprint therefore sums to exactly 112 * 156.
 * Even a fully white texel field fits the 32-bit colour accumulators. */
static unsigned smallFace99(const uint32_t *pixels,int w,int h,int x,int y,unsigned bg){
    const unsigned den=112u*156*255;
    int x0=x*112,x1=x0+112,y0=y*156,y1=y0+156;
    unsigned a=0,r=0,g=0,b=0;
    const int start=x0/w;
    for(int sy=y0/h;sy*h<y1;sy++){
        int top=sy*h,bot=top+h;
        unsigned dy=(bot<y1?bot:y1)-(top>y0?top:y0);
        for(int sx=start;sx*w<x1;sx++){
            unsigned c=pixels[sy*112+sx];
            if(!(c>>24))continue;
            int l=sx*w,end=l+w;
            unsigned dx=(end<x1?end:x1)-(l>x0?l:x0);
            unsigned weight=dx*dy*(c>>24);
            a+=weight;r+=weight*((c>>16)&255);g+=weight*((c>>8)&255);b+=weight*(c&255);
        }
    }
    if(!a)return bg;
    a=den-a;
    r=(r+a*((bg>>16)&255)+den/2)/den;
    g=(g+a*((bg>>8)&255)+den/2)/den;
    b=(b+a*(bg&255)+den/2)/den;
    return 0xff000000u|(r<<16)|(g<<8)|b;
}
static inline int axisFace99(int i,int n,int count){
    int v=(2*i+1)*n*128/count-128;
    return v<0?0:v>(n-1)*256?(n-1)*256:v;
}
/* Remove the original arcade frame before filtering. Compositing all
 * taps against the SAME destination colour rejects hidden border RGB. */
static inline unsigned tapFace99(unsigned c,int y,unsigned bg,int matte,int active){
    unsigned a=c>>24;
    if(matte){
        if(a<=94 || (a<=216 && (y==3 || y==4 || y==152 || y==153)))return bg;
        a=((a-94)*255+80)/161;
        if(!active)c=((c&0xfcfcfcu)>>2)+((c&0xf8f8f8u)>>3);
    }
    return a?blend48(bg,c,a+(a==255)):bg;
}
static void drawFace99(const uint32_t *pixels,int w,int h,int left,int top,int step,int matte,int active){
    if(w<=0 || h<=0 || w>640 || h>480 || top<0 || top+h>480 ||
       (step!=1 && step!=-1) || left<0 || left>=640 ||
       left+(w-1)*step<0 || left+(w-1)*step>=640)return;
    int xs[640];
    if(h>156)for(int i=0;i<w;i++)xs[i]=axisFace99(i,112,w);
    for(int j=0;j<h;j++){
        uint32_t *dst=ui48->out+(top+j)*640+left;
        if(h<156){
            for(int i=0;i<w;i++)dst[step*i]=smallFace99(pixels,w,h,i,j,dst[step*i]);
        }else if(h==156 && w==112){
            for(int i=0;i<w;i++)dst[step*i]=tapFace99(pixels[112*j+i],j,dst[step*i],matte,active);
        }else if(h>156){
            int v=axisFace99(j,156,h),y=v>>8,y2=y<155?y+1:y;
            const uint32_t *a=pixels+112*y,*b=pixels+112*y2;
            for(int i=0;i<w;i++){
                int x=xs[i]>>8,x2=x<111?x+1:x;
                unsigned bg=dst[step*i],fx=xs[i]&255;
                unsigned hi=blend48(tapFace99(a[x],y,bg,matte,active),tapFace99(a[x2],y,bg,matte,active),fx);
                unsigned lo=blend48(tapFace99(b[x],y2,bg,matte,active),tapFace99(b[x2],y2,bg,matte,active),fx);
                dst[step*i]=blend48(hi,lo,v&255);
            }
        }
    }
}
