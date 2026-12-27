# the big rooms, the ones with stairs, balconies and a sky. laid out by hand, after everything else has been stretched. By Jay Chugstein. MIT License.
import builtins
RX={r['id']:i for i,r in enumerate(R)}
def clear(r,keep=()):
    k=[t for t in T if t['room']==RX[r]]
    for t in k:
        if not any(q in t for q in('j','sp','keep','k','p','n')) and t['spr'] not in keep:T.remove(t)
def put(r,spr,x,y,text="",**k):T.append(dict(room=RX[r],spr=spr,x=x,y=y,text=text,**k))
def move(r,spr,n,x,y,**k):
    q=[t for t in T if t['room']==RX[r] and t['spr']==spr][n];q['x'],q['y']=x,y;q.update(k)
CUSTOM.update({'shouse':(3,3,3),'hrow':(1,8,8),'hop':(1,3,1),'skyl':(3,2,2),'chim':(2,2,2),'vane':(1,1,1),'garg':(1,1,1),'wallup':(2,1,1),'bframe':(1,1,1),'bigcask':(3,2,2),'lantern':(1,1,1),'clap':(1,1,1)})
NOGO={}
# ---- the foyer: stairs you can climb, and a balcony over your head
q=R[RX['foyer']];q['w'],q['h']=15,9
keepf=('stairs','armour','gclock','bust','htab','stool','plant','couch')
clear('foyer',keepf);C=[t for t in T if t['room']==RX['foyer'] and t['spr']=='couch'];T.remove(C[1])
move('foyer','stairs',0,9,3,text="There's a cupboard under the grand stairs. It's full of smaller stairs.");move('foyer','armour',0,1,1);move('foyer','armour',1,5,1)
move('foyer','portrait',0,6,0);move('foyer','gclock',0,0,1);move('foyer','bust',0,14,7);move('foyer','htab',0,4,6);move('foyer','stool',0,12,7);move('foyer','plant',0,0,8);move('foyer','plant',1,14,8);move('foyer','couch',0,8,4)
put('foyer','bframe',0,6,"The fanciest frame in the house, and it's wrapped all around Lady Mortimer's favourite soup spoon.",flat=1)
NOGO['foyer']={(x,y) for x in range(7,14) for y in(1,3) if (x,y)!=(13,1)}-{(13,3)}
D[:]=[('foyer','l',3)+d[3:] if d[0]=='foyer' and d[3]=='hall1' else ('foyer','u',3)+d[3:] if d[0]=='foyer' and d[3]=='east' else d for d in D];LIFT['foyer']=('u',14)
# ---- up on the balcony. the same floor plan as the foyer, one storey higher
def new(id,name,fl,w,h,floor,wall,dark,theme,map):R.append(dict(id=id,name=name,fl=fl,w=w,h=h,floor=floor,wall=wall,dark=dark,theme=theme,map=map));RX[id]=len(R)-1
new('balc','THE BALCONY',2,15,9,'tile','panel',0,'hall',(76,18,14,12))
NOGO['balc']={(x,y) for x in range(1,15) for y in range(2,9)}
for x,s in((3,"A painting of the front door, open. It must be very old."),(7,"A painting of the foyer, from up here. You're in it. So is somebody behind you."),(11,"The Mortimer family tree. ELEANOR is on one branch. On the other, somebody scratched out a name.|The line under it keeps on going.")):put('balc','picture',x,0,s)
for x in(1,5,9,13):put('balc','sconce',x,0)
put('balc','bust',14,1,"A bust, looking down at everybody. It's had years of practice.");put('balc','bframe',0,2,"Little pencil lines on the wall. Somebody measured a child here, every birthday, up to nine.",flat=1)
D+=[('foyer','u',12,'balc','d',12,None,3),('balc','l',5,'clara','r',3,'RED KEY',6)]
R[RX['balc']]['map']=(90,18,14,12)
# ---- the hedge garden, and the little stone house with the steps going down
new('hedge','THE HEDGE GARDEN',1,14,9,'grass','sky',0,'yard',(1,55,16,6))
put('hedge','shouse',5,4,"MORTIMER, it says over the door. The steps go down into the dark. It's breathing cold air at you.")
put('hedge','hrow',0,8,"The hedge rustles. Something in there is counting to a hundred.");put('hedge','hrow',13,8,"Somebody trimmed this hedge last week. Nobody has worked here since 1892.")
put('hedge','hop',3,7,"Chalk squares, for hopscotch. Whoever drew them only ever got to nine.",flat=1);put('hedge','bench',10,3,"A garden bench. There are two dents in it, a big one and a small one.");put('hedge','lamp',9,5);put('hedge','lamp',3,2);put('hedge','pumpkin',12,6,"A pumpkin with a candle in it. The candle is winning.");put('hedge','rosebush',2,4,"White roses. One of them has been painted red, but they gave up half way.")
D+=[('yard','l',6,'hedge','d',10,None,0),('hedge','u',6,'crypt','u',10,'IRON KEY',4)]
# ---- the roof
new('roof','THE ROOFTOP',4,16,9,'stone','sky',0,'yard',(61,28,20,12))
put('roof','skyl',6,5,"You look down through the glass. The foyer is a long, long way down. Somebody very small waves up at you.")
put('roof','chim',2,2,"The kitchen chimney. It smells like soup, even up here. There's a kite caught on it, with EDIE on the tail.");put('roof','chim',12,3,"A cold chimney. Something in it says 'ho ho ho', then coughs.")
put('roof','garg',5,1,"A stone gargoyle. It's looking at the garden. It was looking at you a second ago.");put('roof','garg',10,1,"This gargoyle has a bird's nest on its head. It looks proud of it.")
put('roof','vane',14,5,"A weathervane. It points at you, wherever you stand.")
put('roof','chair',3,7,"A deck chair, and a very old bottle of sun cream. Optimistic.");put('roof','bones',14,8,"He came up to fix a tile in 1893, and then he looked down.")
D+=[('bell','r',4,'roof','l',5,None,0),('roof','d',10,'hedge','u',11,'@LADDER',5)]
q=[t for t in T if t.get('k')=='BELL CLAPPER'][0];del q['k'];q['text']="A box of dolls. They've left a gap, exactly the shape of a bell clapper."
put('roof','clap',12,6,"An iron clapper, as long as your arm, right where it landed. That's a big dent.#A big dent in the roof. The bell must have been REALLY loud.",k='BELL CLAPPER')
# ---- the wine cellar
clear('wine',('rtable','stool','bones','wine'))
W_=[t for t in T if t['room']==RX['wine']]
for t in W_:
    if t['spr']=='stool' or (t['spr']=='wine' and 'k' not in t):T.remove(t)
move('wine','wine',0,5,1);move('wine','bones',0,0,6);move('wine','rtable',0,8,6);
for t in W_:
    if t['spr']=='barrel':t['x'],t['y']=3,8
put('wine','bigcask',1,2,"A cask as big as a shed. Somebody has scratched a door on it, from the inside.");put('wine','bigcask',12,3,"DO NOT OPEN UNTIL 1893, says the tag. The tap drips. It isn't wine. It's too thick to be wine.")
put('wine','wallup',9,0,"An archway, all bricked up. The bricks are newer than the wall. Somebody behind them is knocking, very politely.")
put('wine','wine',7,1,"One red bottle, right in the middle of all the dusty ones. There's no wine in it. There's a KEY in it, bright red.#An empty red bottle. It's still a little bit warm.",k='RED KEY')
put('wine','stool',7,6,"");put('wine','stool',11,6,"Somebody left in the middle of a drink. The glass is full of dust.");put('wine','lantern',5,4,"An old lantern, swinging. There's no wind down here.",flat=1);put('wine','barrel',12,8,"");put('wine','barrel',11,8,"Mortimer Red, 1892. Thirteen bottles short.");put('wine','skull',14,8,"He says the '91 was better.")
put('wine','sconce',4,0);put('wine','sconce',11,0)
MOVED=dict(FOYER_IN=(9,8),FOYER_WAKE=(4,4),N1=(9,5));DROW={('foyer','u',12):2,('balc','d',12):1,('hedge','u',6):5}
# ---- behind the red door. nobody's been in here since she left
new('clara',"CLARA'S ROOM",2,11,7,'plank','paper',0,'bed',(77,19,12,12))
put('clara','window',1,0,"The window she climbed out of. There's still a red ribbon tied to the latch.");put('clara','wardrobe',2,1,"Two dresses, and a lot of empty hangers. She packed in a hurry.")
put('clara','desk',3,1,"Letters. TO EDIE. TO EDIE. TO EDIE. A birthday card, every year. Somebody sent them all back.")
put('clara','rtable',5,1,"",act='LAMP');put('clara','mirror',8,1,"There's a photo stuck in the frame. CLARA, 1889. She's laughing. She has wild, curly hair.|...You look in the mirror. You look at the photo. You look in the mirror.")
put('clara','bigbed3',7,5,"Clara's bed. Somebody has changed the sheets every week for a hundred and thirty years. Finch, probably.")
put('clara','globe',1,4,"A globe. There's a red pencil line on it, from this house to a little town not far away. It's your town.")
put('clara','teddy',3,4,"A brand new teddy bear, still in its ribbon. FOR EDIE, WHEN SHE'S BETTER.")
put('clara','gramo',1,6,"A gramophone. The record is called MY SISTER CAN'T SING, by CLARA M. You can hear somebody trying not to laugh.")
put('clara','rug43',4,5,"",flat=1);put('clara','sconce',4,0)
D.append(('hall2','r',2,'clara','l',3,'RED KEY',6))
# ---- hang it straight: candles either side of a door, pictures in the middle of a wall, nothing hiding behind anything
def hang(r,spr,*xs):
    q=[t for t in T if t['room']==RX[r] and t['spr']==spr];assert len(q)==len(xs),(r,spr,len(q),len(xs))
    for t,x in zip(q,xs):t['x']=x
hang('hall1','sconce',2,6,8,12,16,20);hang('hall1','armour',13);hang('hall1','picture',22);hang('hall1','cage',24)
hang('hall2','sconce',3,7,11,15,19,23);hang('hall2','armour',10)
hang('hall3','sconce',2,6,10,14,20,24);hang('hall3','bust',15);hang('hall3','flamp',9)
hang('gallery','sconce',2,15);hang('study','sconce',1,11);hang('parlour','window',1,3)
hang('mhall','mirror',5,8,11,14,17,20,2);hang('mhall','sconce',3,6,9,12,15,18);hang('mhall','flowers',9,13);hang('mhall','bust',0);hang('ante','candle',4,8);hang('east','bust',17)
hang('trophy','shield',5,10);hang('east','armour',2,8,14,20);hang('east','sconce',4,10,16,22);hang('east','banner',6,12,18,24)
order={builtins.id(t):i for i,t in enumerate(T)};T.sort(key=lambda t:(t['room'],order[builtins.id(t)]))
# ---- the map: every door on it goes where the real one goes
for _i,_m in dict(hedge=(1,34,12,14),yard=(14,34,14,14),grave=(14,19,14,14),conserv=(29,30,16,26),hall1=(29,24,58,5),pantry=(46,30,11,10),kitchen=(58,30,13,10),garage=(72,30,15,12),pool=(46,42,22,13),foyer=(88,17,22,18),parlour=(29,11,16,12),dining=(46,11,22,12),cloak=(69,11,14,12)).items():R[RX[_i]]['map']=_m
