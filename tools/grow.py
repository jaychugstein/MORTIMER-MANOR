# makes every room about twice as big. it slides whole rows and columns of floor in where they don't cut anything in half,
# so whatever was arranged stays arranged, and doors, the elevator and a few named spots all move with it. By Jay Chugstein. MIT License.
def grow(R,T,D,LIFT,size,FIX):
    RI={r['id']:i for i,r in enumerate(R)};MX=[];MY=[]
    for i,r in enumerate(R):
        w,h=r['w'],r['h'];hall=h==4 and w>=14
        W,H=FIX.get(r['id'],(26 if w==16 else 23,5) if hall else (min(31,round(w*1.42)),max(h+2,round(h*1.42))))
        th=[]
        for t in T:
            if t['room']!=i or t['spr']=='sconce':continue
            a,b,s=size(t['spr']);th.append((t['x'],t['x']+a-1,t['y']-(0 if t.get('flat') else 0),t['spr'],t.get('flat'),max(1,s) if not t.get('flat') else 1,b))
            if t.get('flat'):th[-1]=(t['x'],t['x']+a-1,t['y'],t['spr'],1,b,b)
        dn=[p for a,sa,pa,b,sb,pb,l,k in D for q,s,p in((a,sa,pa),(b,sb,pb)) if q==r['id'] and s in'ud']+([LIFT[r['id']][1]] if r['id'] in LIFT else [])
        def cx(c):      # what it costs to put a new column just before column c
            v=0
            for x0,x1,y,sp,f,s,b in th:
                if x0<c<=x1:return 99
                for X0,X1,Y,SP_,F,S_,B in th:
                    if x1==c-1 and X0==c and abs(Y-y)<=1 and not f and not F:v+=3 if sp==SP_ or y==Y else 1
            return v
        def cy(c):
            v=0
            if c<=2:return 99
            for x0,x1,y,sp,f,s,b in th:
                if y-s+1<c<=y:return 99
                for X0,X1,Y,SP_,F,S_,B in th:
                    if y==c-1 and Y-S_+1==c and X0<=x1 and x0<=X1:v+=4
            return v
        def pick(n,lo,hi,cost,mid,sym):
            use={};
            for k in range(n):
                best=None
                for c in range(lo,hi):
                    q=cost(c)
                    if q>=99:continue
                    u=use.get(c,0);near=sum(v for a,v in use.items() if abs(a-c)<2)
                    side=sum(v*(1 if a>mid else -1 if a<mid else 0) for a,v in use.items());g=1 if c>mid else -1 if c<mid else 0
                    s=q*1.1+u*1.6+near*.7+(2.2*max(0,side*g) if sym else 0)+abs(c-mid)*.02
                    if best is None or s<best[0]:best=(s,c)
                use[best[1]]=use.get(best[1],0)+1
            return use
        ux=pick(W-w,1,w,cx,w/2,True);uy=pick(H-h,2,h,cy,h*.55,False)
        mx=[x+sum(v for c,v in ux.items() if c<=x) for x in range(w)];my=[y+sum(v for c,v in uy.items() if c<=y) for y in range(h)];MX.append(mx);MY.append(my);r['w'],r['h']=W,H
    for t in T:t['x'],t['y']=MX[t['room']][t['x']],MY[t['room']][t['y']]
    f=lambda q,s,p:(MX if s in'ud' else MY)[RI[q]][p] 
    for k,(a,sa,pa,b,sb,pb,l,look) in enumerate(D):D[k]=(a,sa,f(a,sa,pa),b,sb,f(b,sb,pb),l,look)
    for k,(s,p) in LIFT.items():LIFT[k]=(s,f(k,s,p))
    return lambda q,x,y:(MX[RI[q]][x],MY[RI[q]][y])
