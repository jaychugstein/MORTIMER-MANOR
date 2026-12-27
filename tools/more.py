# everything that moved in when the rooms got bigger. By Jay Chugstein. MIT License.
_RI={r['id']:i for i,r in enumerate(R)}
def add(id,*things):
    for t in things:
        k=dict(t[4]) if len(t)>4 else {};T.append(dict(room=_RI[id],spr=t[0],x=t[1],y=t[2],text=t[3] if len(t)>3 else "",**k))
def mv(id,what,n,**k):
    q=[t for t in T if t['room']==_RI[id] and t['spr']==what][n];q.update(k)
FLAT=dict(flat=1)
add('foyer',('pillar',3,4),('pillar',14,4),('pillar',3,8,"A marble pillar. Someone has measured a child against it, up to age nine."),('pillar',14,8),('couch',2,10,"A bench for visitors. The cushions say GO and HOME."),('couch',14,10),('picture',12,0,"A painting of the front door, open. It must be very old."))
add('hall1',('flamp',1,1),('couch',7,1,"A bench. It creaks before you sit on it."),('armour',12,1,"A suit of armour with its hand out. It wants a high five."),('bust',21,1,"A bust of a man who was proud of his chin."),('cage',23,1,"A birdcage. The bird is a very good drawing of a bird."))
mv('parlour','rug43',0,spr='rug63',x=5);mv('parlour','arml',0,x=6)
add('parlour',('flamp',5,1,"A tall lamp. It leans in to listen."),('flamp',11,1),('rtable',12,7,"A card table. Somebody is winning. Nobody is here."),('chair',11,7),('chair',14,7),('chest',2,6,"Board games. SNAKES AND SNAKES. SORRY, REALLY. GUESS WHERE."),('cage',1,6,"A parrot, stuffed. 'Help,' it says, in a very small voice."))
add('dining',('rtable',2,8,"The children's table. All the forks are bent, on purpose."),('stool',1,8),('stool',4,8),('couch',13,9,"A couch for after dinner. Somebody undid its top button."),('plant',0,9),('plant',17,9),('bust',16,1,"He's looking at your elbows. They're off the table."))
add('cloak',('hats',1,1,"Coats for giants. No. Just one giant."),('hats',9,1),('chesto',2,6,"Twelve pairs of boots, all pointing at the exit."),('chest',7,6,"Scarves. They're all tied together. You pull. It never ends."),('rug43',4,5,"",FLAT))
add('kitchen',('counter',14,1,"Turnips, stacked like cannonballs."),('counter',15,1),('work3',13,7,"Somebody was making a pie. The pie is still being made."),('stool',12,7),('counter',2,7,"Onions. You're not crying. It's the onions."),('counter',3,7),('cage',4,7,"A lobster tank. The lobster has the key."),('sacks',3,9,"Potatoes. Hundreds of eyes."),('barrel',16,9,"Pickles. One of them is a toe.|It's a pickle."),('barrel',17,9))
add('pantry',('goods',7,1,"Nineteen jars of pickles. All the same pickle."),('goods',8,1),('work3',4,4,"A table for sorting beans. Good. Good. Good. Eye."),('barrel',8,6),('barrel',9,6,"Vinegar. It's in a mood."))
add('conserv',('lupin',4,3),('thistle',13,3),('pitcher',2,3,"A pitcher plant, eating a smaller pitcher plant."),('pitcher',14,8),('shroom',4,9,"Mushrooms, in a perfect ring. You step around it. Good choice."),('toadstool',12,9),('planter',5,10),('planter',11,10),('statue',2,8,"A stone lady wearing the garden like a coat."),('bench',12,8,"A stone bench. The moss has saved you a seat."),('cattail',6,8),('lily',11,6),('fern',6,2),('fern',11,2),('lupin',15,5),('thistle',2,10))
T[:]=[t for t in T if t['room']!=_RI['garage']]      # the garage gets its own plan: the car's in the middle, on show, and everything else keeps out of its way
add('garage',('gdoor',7,0),('pegs',12,0),('wheelw',0,1,"Carriage wheels. All four are flat, but only on top."),('ladder',3,1,"It leans on nothing at all."),('desk',12,1,"A workbench. Someone was building a very small coffin. Or a birdhouse."),('toolb',14,1,"Every tool, in order of size, and one spoon."),('paint',15,1,"Boxes and boxes. One is labelled MORE BOXES."),('crate',16,1,"A picnic basket for thirteen, never opened."),('crate',17,1),
 ('carmat',5,7,"",FLAT),('bigcar',6,6,"The Mortimer Phantom, 1892. It's years ahead of its time. The engine is cold. The horn honks once.#Honk.",act('CAR')),('lamp',3,4),('lamp',15,4,"A garage lamp. It's looking at the car. Everything in here is."),
 ('pump',1,4,"A petrol pump, right here in the garage. Nobody has invented petrol yet."),('tires',16,5,"Spare tires, with white walls. One of them is asleep."),('work3',1,8,"A map of every road out of here. They all bend back."),('barrel',0,9),('drill',5,9,"A big drill. There's no hole to go with it."),('barrel',13,9,"It's only rainwater. Mostly."),('bike',15,8,"A small yellow bicycle. The bell still works."),('sacks',17,9))
add('pool',('pillar',4,5),('pillar',14,5),('pillar',4,9),('pillar',14,9,"A pillar, like the Romans had. It's sweating."),('chair2',2,6,"A lounge chair with a towel on it. Somebody saved this spot in 1891."),('chair2',2,7),('bench',8,10,"A long wet bench. The wet part moves over for you."),('balls',12,10,"Beach balls. One of them blinks."),('hats',16,1,"Thirteen towels. All damp. All of them."))
add('yard',('lamp',7,3),('lamp',11,3),('lamp',7,9,"A garden lamp, blinking in code. It says 'hi'."),('lamp',11,9),('whitepine',0,5,"A crooked pine. It's leaning away from the house."),('woodp',15,4,"Firewood, stacked by someone who had a lot to think about."),('stumpy',5,4,"A stump with an axe in it. The stump doesn't mind any more."),('flowers',6,6),('flowers',12,6),('lupin',0,8),('lupin',17,7),('shroom',2,4))
add('grave',('grave2',0,8,"A very small stone. GOLDIE, 1888. HE WAS A FISH."),('grave',17,9,"This one just says OOPS."),('grave2',11,8,"HERE LIES A STEP LADDER. I NEVER KNEW MY REAL LADDER."),('whitepine',0,4,"A pine full of crows, all reading the names."),('lamp',6,5),('lamp',10,5,"A gas lamp. It burns blue out here."),('shroom',4,8),('toadstool',12,4),('log',11,10,"A log to sit on, when it all gets a bit much."),('stumpy',0,10))
add('cland',('shelf',4,1,"Candles, matches, and a map of the exit. The exit is crossed out."),('bones',7,1,"A skeleton, waiting for the elevator. He's been waiting a while."),('sacks',3,6),('barrel',1,6))
add('wine',('rtable',7,5,"A tasting table. One glass is still spinning."),('stool',6,5),('stool',9,5),('wine',2,5,"Mortimer White. It went pale all by itself."),('wine',12,5,"Somebody drew a face on every cork."),('bones',0,1,"A skeleton with a corkscrew. So close."))
add('crypt',('pillar',1,5),('pillar',12,5),('bench',6,6,"A cold stone pew. Somebody has left a cushion on it. Nice."),('bench',6,8),('bones',12,9,"He isn't with anybody. He just likes the quiet."),('candle',1,9),('bust',12,1,"The first Mortimer. He started the whole soup thing."))
mv('coal','ladder',0,spr='chute')
add('coal',('sconce',4,0),('shelf',3,1,"Shovels, sorted by regret."),('coalp',0,6,"A mountain of coal. It shifts a little, like something turning over in bed."),('rails',4,4,"",FLAT),('minecart',7,4,"A coal cart. This is the good coal. They keep it for guests."),('pump',10,6,"A hand pump. It pumps out dark."),('barrel',10,1))
add('boiler',('ladder',14,1,"Up to a pipe. The pipe goes up to another ladder."),('work3',10,6,"A bench of little brass wheels. None of them fit anything."),('stool',13,6),('barrel',0,8),('barrel',1,8,"Steam. A whole barrel of it, somehow."),('crate',3,8),('wstove',4,1),('gears',2,5,"Spare gears for the elevator. They turn when they think you aren't looking."))
add('workshop',('work3',6,5,"Half a birdhouse. Half a bird.|The bird is fine. He's just behind it."),('ladder',9,1,"A ladder with one step missing. It's on the bench, being a shelf."),('log',7,6),('manq',10,6,"A scarecrow, not finished. It's scared of you."),('sacks',4,1,"Sawdust. It's snoring."))
mv('storage','manq',0,spr='dsheet1')
add('storage',('srack',5,5,"Halloween decorations. They look a bit cheap next to everything else."),('srack',1,5,"Lost property. A left shoe, a set of teeth, a Tuesday."),('cases',9,8,"More suitcases. One of them is ticking.|It's a clock. It says midnight."),('gramo',12,5,"A gramophone. It only knows the end of the song."),('bike',9,5,"A bicycle built for two. Both of them are still on it."),('anchor',13,5,"An anchor. The nearest sea is nowhere near here."),('hats',4,1))
add('hall2',('bust',2,1,"A bust in sunglasses. No idea."),('case2',16,1,"A case of lost gloves, all with labels. LEFT. LEFT. LEFT."),('armour',11,1,"It salutes. You salute. It doesn't stop saluting."),('flamp',24,1))
T[:]=[t for t in T if not(t['room']==_RI['library'] and t['spr']=='books' and False)]
for q in[t for t in T if t['room']==_RI['library'] and t['spr']=='books' and t['x'] in(27,28) and t['y']>3]:q['x']-=1
add('library',*[('books',x,1,s) for x,s in((1,""),(5,"ARE YOU BEING FOLLOWED? A picture book."),(8,"101 USES FOR A LEFT GLOVE."),(10,""),(17,"The tall books. They look down on the others."),(18,""),(21,"GHOSTS AND HOW TO THANK THEM."),(24,""),(25,"A cookbook with one recipe. Guess."))],
 ('flamp',11,4),('flamp',18,4,"A reading lamp. It dims itself for the sad parts."),('rtable',9,15,"A chess table. White is about to lose to nobody."),('chair',8,15),('chair',11,15),('rtable',19,15,"A jigsaw of this library. The last piece is you, standing here."),('chair',18,15),('chair',21,15),('bust',0,10,"A bust of a librarian. SHH, she says, without moving."),('bust',29,10))
mv('library','globe',1,x=17);mv('library','globe',0,x=12)
mv('study','rug43',0,x=4)
add('study',('candle',4,1),('candle',9,1),('armr',10,6,"Her reading chair. The book on it is SEANCES FOR BEGINNERS."),('flamp',11,6),('case2',1,7,"Her spells, sorted by how badly each one went."),('globe',12,1,"A globe with one house drawn on it."),('plant',0,8),('plant',12,8))
add('music',('chairb',7,6),('chairb',12,6),('chairb',7,9),('chairb',12,9),('plaque',9,3,"The conductor's stand. The music just says LOUDER."),('flamp',0,9),('flamp',17,9),('cage',0,1,"A canary that only sings in minor."),('bust',12,1,"A composer. He's holding his ears."))
add('bath',('rug43',3,6,"",FLAT),('hats',8,1,"Bathrobes, 1892. They come with their own hats."),('chair2',10,5,"A wicker chair full of ducks.|Not the rubber kind."),('scale',8,7,"A scale. It says ONE AT A TIME, PLEASE."),('shelf',0,1,"Soaps, shaped like all the people who used them."),('stool',1,6))
add('bridal',('rtable',2,5,"A wedding cake, five floors tall. A slice is gone. The mice look guilty."),('manq',11,5,"Her dress hung here. She's wearing it."),('parcels',1,8),('parcels',2,8,"Wedding presents. Eleven toasters. It's 1892. Nobody knows what they are."),('parcels',1,7),('armr',12,8,"William's chair. He's early. He's always been early."),('flowers',4,1),('flowers',0,9),('flowers',13,9))
add('gallery',('couch',8,8,"A bench for looking at art. The art looks back."),('waxk',2,6,"A wax king. He's softer than he looks."),('waxk',15,6,"The wax king's brother. They don't talk."),('easel',6,8,"A painting of a painting of a painting. It goes on."),('easel',12,8,"A blank canvas, called FOG. It won a prize."),('case2',5,1,"Old coins. Someone has drawn a moustache on every one."),('case2',15,1))
add('linen',('wardrobe',5,1),('sacks',0,5,"Pillowcases, full of smaller pillowcases."),('sacks',1,5),('stool',3,5))
add('hall3',('flamp',6,1),('bust',10,1,"She's got a cobweb on her nose. It suits her."),('case2',16,1,"Birds' eggs. One of them is a doorknob."),('plant',25,1),('couch',19,1,"A window seat, with no window."))
add('ladybed',('rtable',13,7,"Tea for two. One cup is empty. One was never touched."),('chair',12,7),('stool',15,7),('cradle',2,6,"An old cradle, with a ribbon on it. EDIE, 1883."),('rockh',2,9,"A rocking horse that nobody has let gather dust."))
add('nursery',('tent',13,8,"A blanket fort. NO GROWN UPS, says the sign. You're allowed. You asked nicely."),('balls',11,8,"Marbles. Somebody's losing them."),('plaque',5,8,"A tiny blackboard. 1 + 1 = BOO."),('stool',3,9),('stool',5,9),('blocks',12,6),('dollh',2,4,"A smaller doll's house, for when the dolls visit."))
mv('nursery','toys',0,x=5)
add('maid',('clothes',5,7,"The washing line. The shirts are dancing."),('umbl',3,1,"Brooms. One of them is still warm from flying."),('hats',6,1,"Aprons. ROSE, ROSE, ROSE, and one that says BOSS."),('sacks',0,8),('stool',2,7),('chest',10,8,"Mousetraps, each one with a tiny pillow."))
add('sewing',('rug43',5,7,"",FLAT),('chairb',6,7),('shelf',3,1,"Ten thousand buttons. They're all looking up."),('manq',10,5,"This one has your measurements.|All of them."),('clothes',1,5,"Somebody's costume. It has too many sleeves, and they all fit."),('chest',10,8,"Ribbons. They tie themselves when they're happy."))
mv('trophy','rug43',0,spr='rug63',x=6)
add('trophy',('trophy',11,1,"BEST GARDEN, 1889. BEST SOUP, 1890. BEST SCREAM, 1892."),('couch',8,6,"A tiger skin couch. It's purring. It isn't a very brave tiger."),('bones',0,9,"The sign says THE ONE THAT DIDN'T GET AWAY."),('chest',10,9,"Medals. They're all for second place."),('bust',13,1,"The Colonel, in bronze. The moustache is a separate piece."))
add('smoking',('rug43',6,5,"",FLAT),('rtable',12,7,"A card table. The king of spades has left the game."),('chair',11,7),('chair',14,7),('chest',1,6,"A box of cigars. One of them is telling a long story."),('goods',14,1),('flamp',5,1),('hats',10,1,"Smoking jackets. They're still smoking."))
add('attic',('rockh',9,4,"A rocking horse, facing the wall. What did you do?"),('oculus',5,0,"The moon, very close. It looks a bit worried about you."),('moonb',5,4,"",FLAT),('gramo',12,4,"A gramophone. You wind it up. It asks you to stop."),('cases',10,6,"Summer clothes. They've never been needed."),('bones',13,1,"The last attic inspector. He gave it two stars."),('dsheet',2,4,"An armchair under a dust sheet. The sheet says 'boo', but its heart isn't in it."),('chest',9,1),('sacks',3,6))
add('store',('trains',0,6,"A train set. The little station is called DON'T."),('balls',4,6),('blocks',10,4,"These blocks spell BE NICE."),('drums',10,6,"Toy drums. Banned since 1887."),('horse',3,1,"A toy horse, life size. Who was this FOR?"),('theatre',7,5,"A puppet show. It's about a boy in a big house. You decide not to watch the end."))
add('observ',('lens',1,7,"The big spare lens. You look enormous. You feel enormous."),('desk',9,7,"A letter to the stars, asking about the weather."),('chairb',10,8),('shelf',0,1,"Star books. Every margin has a small drawing in it, and a big one next to it."),('case2',4,1,"Bits of the moon. They taste of nothing. You're told."),('plant',12,8))
add('bell',('chair',2,6,"Finch's chair, for between the dings."),('barrel',10,8,"Ear plugs. A whole barrel. Sensible."),('crate',0,8,"Spare dongs."),('sacks',1,8),('log',7,8,"A beam that fell down. It's been told."),('bust',3,1,"A bust with cotton in its ears."))
add('mhall',('mirror',20,1,"In this one you're holding a five star review."),('mirror',1,1,"In this one you're very, very small."),('flowers',8,1),('flowers',12,1),('bust',19,1))
add('seance',('toys',10,5),('blocks',11,6,"These ones spell HI JAY."),('rockh',1,8,"It isn't rocking. It's waiting its turn."),('easel',12,1,"A drawing of two people holding hands. One is very tall."),('balls',4,7),('chair',8,6),('trains',8,8,"A train set. The station is called HOME."))
add('treasury',('pillar',3,5),('pillar',9,5),('coins',1,7),('coins',11,7),('coins',1,8),('coins',11,8,"You make a gold angel."),('coins',10,1),('chesto',2,6,"A chest full of smaller chests."),('chest',10,6,"Crown polish. A LOT of crown polish."),('armour',12,1,"The guard. He's asleep. He snores in armour."),('armour',0,1))
add('east',('bust',10,1,"This one is whispering your name. It's getting it wrong."),('armour',24,1,"It's packing a suitcase."),('couch',15,1,"The last seat before the last door."))
add('ante',('armour',3,1,"Its knees are knocking."),('armour',9,1),('pillar',0,8),('pillar',12,8),('candle',5,8),('candle',7,8))
add('ballroom',('pillar',0,4),('pillar',20,4),('pillar',0,1),('pillar',20,1),('tuba',14,1),('drums',15,1,"The band is on a break. It's been a very long break."),('guitar',17,1),('couch',2,12,"For guests who are too shy to dance."),('couch',17,12),('bouquet',4,1),('plant',0,12),('plant',20,12))
mv('ballroom','bouquet',0,x=19)
for q in(6,13):add('foyer',('banner',q,0))
for q in(3,7,16,22):add('east',('banner',q,0))
for q in(4,16):add('ballroom',('banner',q,0))
for q in(1,11):add('ante',('banner',q,0))
for q in(2,9):add('trophy',('shield',q,0))
for q in(8,10):add('dining',('banner',q,0))
add('workshop',('pegs',1,0));add('bath',('fscreen',1,4,"A folding screen. There's nobody behind it. There's nobody behind it a lot."));add('bridal',('fscreen',12,3,"A folding screen, with a dress thrown over it. The dress is folding too."))
add('trophy',('bear',13,6,"A bear, seven feet tall. The plaque says HE STARTED IT."));add('music',('harp',2,5,"A harp. It plays one note when you look away."))
T.sort(key=lambda t:t['room'])
# ---- the things the little ghosts lost. never in the same room as whoever lost them
def lost(k,room,spr,old,new,then=None):
    q=[t for t in T if R[t['room']]['id']==room and t['spr']==spr and t['text'].startswith(old)];assert len(q)==1,(room,spr,old,len(q));t=q[0];assert not any(x in t for x in('j','n','sp','k','p','act'));t['text']=new+'#'+(then or t['text']);t['keep']=k
lost(0,'conserv','fountain','The fountain is dry',"The fountain is dry. Somebody left a watering can in it.")
lost(1,'sewing','shelf','Ten thousand',"Ten thousand buttons. One of them is velvet, and it's looking right at you.")
lost(2,'attic','manq',"It's wearing","A dressmaker's dummy, in a very nice top hat.","It misses the hat. You can tell.")
lost(3,'garage','toolb','Every tool',"Every tool, in order of size, and one rolling pin.")
lost(4,'library','books','A book that',"A joke book, filed under SERIOUS.","There's a gap here, where something funny used to be.")
lost(5,'workshop','work3','Half a birdhouse',"Half a birdhouse, with a very big door knocker on it.")
lost(6,'wine','rtable','A tasting table',"A tasting table. Next to the glasses there's an old oil lamp.")
lost(7,'gallery','couch','A bench for',"A bench for looking at art. A letter has slipped down the side.")
lost(8,'ladybed','rtable','Tea for two',"Tea for two. Somebody left a glove behind.")
lost(9,'nursery','teddy','Hug the bear',"Two teddy bears. One has a tag that says LINEN CLOSET.")
lost(10,'bath','chair2','A wicker chair',"A wicker chair full of ducks.|One of them is rubber.")
lost(11,'music','drums','Ba dum',"Somebody left a silver flask on the big drum.")

# ---- nothing worth a look can only be reached from behind it, and his case is the first thing he sees
mv('foyer','stool',0,x=11,y=9)
for id,spr,x,y in(('pantry','sacks',0,6),('pantry','barrel',9,6),('pool','barrel',0,10),('workshop','crate',0,6),('storage','barrel',0,8),('storage','cases',9,8),('linen','sacks',0,5),('bell','crate',0,8)):
    if id not in _RI:raise SystemExit((id,sorted(_RI)))
    q=[t for t in T if t['room']==_RI[id] and t['spr']==spr and (t['x'],t['y'])==(x,y)];assert len(q)==1,(id,spr,x,y,[(t['spr'],t['x'],t['y']) for t in T if t['room']==_RI[id] and t['spr']==spr]);q[0]['y']-=1
q=[t for t in T if t['room']==_RI['treasury'] and t['spr']=='coins'];a=[t for t in q if t['text'].startswith('You roll')][0];b=[t for t in q if not t['text'] and t['y']==1][0];b['text'],a['text']=a['text'],''
