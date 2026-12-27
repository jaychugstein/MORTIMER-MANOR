# MORTIMER MANOR: the house, everything in it, and every word. By Jay Chugstein. MIT License.
# run it and it checks the house for mistakes and writes main/world.h
import json,re,sys,os;sys.path.insert(0,'tools')
SP=json.load(open('tools/spr2.json'))
ITEMS=['CELLAR KEY','FUSE','LEVER HANDLE','SHEET MUSIC','SILVER KEY','BUTTON 3','WEDDING RING','FISH','WINDING KEY','ATTIC KEY','IRON KEY','BELL CLAPPER','MOON SEAL','SUN SEAL','STAR SEAL','RED KEY']
ITXT=["It smells like soup.","Fat, brass, and still good.","It belongs on something big.","Four notes. Someone circled them.","Polished until it shines.","It fell off the elevator.","To V, forever. From W.","It's looking at you.","For something small and musical.","It was on the cat's collar.","Cold. Heavy. Older than the house.","The part of a bell that goes DING.","Violet's coin.","Finch's coin.","The twins' coin.","Bright red, and warm. It glows the closer you get to its door."]
IT={n:i for i,n in enumerate(ITEMS)}
EV=['GEAR','INTRO','DBELL','POWER','STUDY','RING','FISHED','BELL','EASTOPEN','SAFE','FUSEIN','HANDLEIN','ANTE','END','TUB','TREAS','SAT','LIFTUSED','CASE','BOXSEEN','VACSEEN','SCANSEEN','THIRTEEN','HORN','PLAYED','RINGIN','WOUND','DINNER','BLACK','RELIT','COATS','LADDER']
EI={n:i for i,n in enumerate(EV)}
GH=['SPIRIT','CHEF','MAESTRO','BRIDE','COLONEL','CAT','TWINS','BUTLER','LADY'];GI={n:i for i,n in enumerate(GH)}
JEWELS=['BLOOD DROP','CHERRY STONE','EMBER RING','RED QUEEN','HEARTSTONE','FOX EYE','NIGHT TEAR','DEEP WATER','BLUE MOTH','COLD STAR',"WIDOW'S PIN",'STORM GLASS','MOSS EYE','SNAKE TAIL','IVY LEAF','GREEN FLAME','POISON DROP','OLD FROG',"WIDOW'S DIAMOND",'ICE TOOTH','FIRST FROST','GLASS KING','WHITE LIE','LAST STAR']
NOTES=["RULES. 1: THEY GO INVISIBLE. TRUST YOUR LIGHTS, NOT YOUR EYES. 2: DO NOT SIT IN THE EMPTY CHAIR. 3: NO PEEKING.",
"December 13, 1892. Twelve guests, and one chair nobody will sit in. I said hello. Nobody said it back. - Edie",
"Soup for THIRTEEN. Who is thirteen? Nobody tells the chef anything. - Gaston",
"The cat gets ONE fish a day. She had nine. - Rose, the maid",
"The spare fuse is hidden where Gaston keeps his good bottles. - Finch, butler",
"To whoever borrows the lever handle: put it BACK. It's in the toolbox. It's always in the toolbox.",
"She left us at MIDNIGHT. I stopped every clock in the house. Stop this one at twelve too, and the wall will let you by. - E.M.",
"The doctor says Edie will not see spring. I will not allow it. - E.M.",
"Everybody important sat for a portrait. The twelve guests did not. I never even learned their names. - Finch, butler",
"I took off my ring to wash, and down the drain it went. Oh, William. - Violet",
"Do NOT wind the music box in the nursery. They wake up. - Rose",
"The dinner guests get smaller every year. Today I found one asleep in the flour. He only remembers his rolling pin. - Finch",
"Dear Clara. I said terrible things the day you left. Edie is very sick. Please come home. Your sister, Eleanor. (It was never sent.)",
"When the tower bell rings, Finch comes to the dining room. He always comes. Even now. - Ida, age 7",
"Mother, I said good night, and you didn't say it back. You ALWAYS say it back. - Edie",
"Miss Clara married for love, and Madam scratched out her name. I have kept it here. She is Mrs. CHUGSTEIN now. - Finch, butler"]
NTITLE=['CRAYON RULES',"EDIE'S DIARY",'SOUP LIST','PANTRY RULES',"BUTLER'S MEMO",'A CROSS NOTE','A TORN PAGE',"LADY M'S DESK",'GALLERY CARD','WET LETTER',"MAID'S WARNING",'CIGAR BOX LID','NEVER SENT','CHILD\'S LETTER',"EDIE'S GOOD NIGHT","FINCH'S SECRET"]
PORT=[('LORD MORTIMER','He died when Edie was very small. The house got quieter.'),('LADY MORTIMER','The eyes are wet. It is oil paint, probably.'),('CHEF GASTON','He is holding thirteen spoons.'),('MISS VIOLET','Painted on the day William asked her.'),('IDA AND OTTO','One of them is always blinking.'),('MAESTRO BRANDT','His fingers have moved since you came in.'),('COLONEL PIKE','He says the moose started it.'),('MR FINCH','Even his portrait has been dusted.'),('JUDGE CRANE','He wrote the will. He looks sorry.'),('DR VALE','The family doctor. He came as fast as he could.'),('MADAME ZORA','Told fortunes at parties. Got every one wrong.'),('UNFINISHED','Curly hair. Holding a PolterPoom. The paint is wet. It is you.')]
R=[];D=[];T=[]
FL=['CELLAR','GROUND FLOOR','SECOND FLOOR','THIRD FLOOR','ATTIC','FLOOR ???','EAST WING']
def room(id,name,fl,w,h,floor='plank',wall='paper',dark=0,theme='hall',map=None,things=()):
    R.append(dict(id=id,name=name,fl=fl,w=w,h=h,floor=floor,wall=wall,dark=dark,theme=theme,map=map))
    for t in things:
        k=dict(t[4]) if len(t)>4 else {};T.append(dict(room=len(R)-1,spr=t[0],x=t[1],y=t[2],text=t[3],**k))
def door(a,sa,pa,b,sb,pb,lock=None,look=0):D.append((a,sa,pa,b,sb,pb,lock,look))
j=lambda n,**k:dict(j=n,**k);n_=lambda n,**k:dict(n=n,**k);s_=lambda n,**k:dict(sp=n,**k);it=lambda n,**k:dict(k=n,**k);act=lambda a,**k:dict(act=a,**k);p_=lambda n:dict(p=n)
S=lambda *xs:[('sconce',x,0,"") for x in xs]
# ------------------------------------------------------------------ ground floor. laid out like a real old manor: every room has a middle, and everything faces it
room('foyer','THE FOYER',1,13,8,'tile','panel',0,'hall',(52,18,22,14),[
 ('stairs',5,1,"The grand stairs. They go up eleven steps, and then there just aren't any more."),
 ('armour',4,1,"An empty suit of armour.#It was facing the other way before."),('armour',8,1,"This one is not empty.|Just kidding. Probably."),
 ('portrait',2,0,"",p_(0)),('gclock',0,1,"A tall clock. It stopped at midnight."),('bust',12,1,"A marble Mortimer. Someone has kissed it on the forehead."),
 ('rug63',4,6,"",dict(flat=1)),('htab',5,5,"A round table with a dead bouquet. There's a note under it.#The flowers are dead. The vase is not dusty.",n_(0)),
 ('stool',9,5,"You put the device down right here. Now there's only a note, in purple crayon: HIDE AND SEEK! FIND YOUR DEVICE, AND I WILL TALK TO YOU. IT IS ASLEEP WITH THE COATS.#The little stool by the door. You don't put things down on it any more.",act('CASE')),
 ('plant',0,7,""),('plant',12,7,"")]+S(1,3))
room('hall1','WEST HALL',1,16,4,'runner','panel',0,'hall',(18,24,33,5),S(1,3,5,7,10,12)+[
 ('picture',9,0,"A painting of the manor. In the painting, one window is lit."),('gclock',8,1,"Tick. Then nothing for a very long time."),('bust',15,1,"A bust with no nose. The nose is in its other hand."),
 ('planter',0,1,"Every plant in here is dead except this one, and it looks nervous.",s_(0))])
room('parlour','THE PARLOUR',1,11,7,'plank','paper',0,'hall',(18,10,14,13),[
 ('globe',0,1,"A globe. It has one country too many."),('window',1,0,""),('window',2,0,""),('hearth',4,1,"The fire is lit. Nobody has been here for years."),('portrait',8,0,"",p_(8)),('piano',9,1,"A small piano. The low notes are full of moths."),
 ('rug43',4,4,"",dict(flat=1)),('arml',3,3,"Somebody was just sitting here. The seat is warm.|Then it isn't."),('armr',7,3,"This chair has an opinion about you."),('stool',5,3,"There's a diary page on the stool.#A stool.",n_(1)),
 ('sofab',4,5,"A green sofa with one very cold cushion.#Still cold.",s_(1)),('plant',0,6,""),('plant',10,6,"")])
room('dining','DINING ROOM',1,13,7,'plank','paper',0,'hall',(34,10,17,13),[
 ('goods',0,1,"Sixty glasses. They all ring, very softly, when you walk by."),('sideb',1,1,"Twelve good plates and one cheap one.",j(1)),('portrait',6,0,"",p_(2)),('hearth',9,1,"The fire has been set for a dinner that never ends."),('gclock',12,1,"It clears its throat but does not chime."),
 ('chair',5,2,""),('chair',7,2,""),('ltable7',3,4,"A long table, set for thirteen. In the middle, a silver dinner bell.",act('DBELL')),('arml',2,3,"It pulls itself out for you. How polite."),('armr',10,3,"You push it in. It comes back out."),
 ('chairb',4,5,""),('chairb',6,5,""),('chairb',8,5,"")])
room('cloak','CLOAKROOM',1,7,5,'plank','paper',0,'hall',(52,10,12,7),[
 ('wardrobe',1,1,"It's full of coats. They hug you.",act('COATS')),('hats',2,1,"Thirteen coats and thirteen hats. Nobody ever went home in them.#Twelve hats now.",s_(2)),('mirror',3,1,"You look great. The man behind you looks tired."),('hats',4,1,""),('umbl',5,1,"A wet umbrella. It hasn't rained inside. Yet."),('stool',0,3,""),('stool',6,3,"")])
room('kitchen','THE KITCHEN',1,13,7,'check','tilew',0,'kitchen',(35,30,16,11),[
 ('fridge',0,1,"An icebox. Something in the back says 'shut the door'."),('sink',1,1,"The tap drips upward."),('platerack',2,1,"A hundred plates, all looking at you."),('range',5,1,"A pot of soup, still bubbling. It has been bubbling for a hundred years.",act('STOVE')),
 ('counter',8,1,"A shopping list, under the carrots.#Carrots, onions, and a finger.|It's a small carrot.",n_(2)),('oven',9,1,"A bread oven big enough to stand in. Please don't."),
 ('work5',4,4,"Flour, with little footprints in it. Cat footprints."),('barrel',0,6,""),('sacks',1,6,""),('stool',5,5,""),('stool',7,5,"")])
room('pantry','THE PANTRY',1,7,5,'check','tilew',0,'kitchen',(18,30,17,11),[
 ('goods',0,1,"Jam, jam, eyes, jam.|Grapes. They're grapes."),('goods',1,1,""),('shelf',2,1,"A list of rules is pinned here.#Rules, rules.",n_(3)),('goods',3,1,""),('goods',4,1,""),
 ('fridge',6,1,"A smaller icebox, humming a sad song. There's one fish in it.#Empty. It hums a sadder song.",it('FISH')),('sacks',0,4,"Flour. Something is breathing in it.",s_(3)),('sacks',1,4,""),('crate',2,4,"MORTIMER MUSTARD. Best before the war. Any war.")])
room('conserv','THE SUN ROOM',1,12,8,'dirt','glass',0,'garden',(18,42,22,14),[
 ('fountain',4,5,"The fountain is dry, but you can hear it."),('tomv',0,1,"Tomatoes. They turned to look at you."),('tomv',11,1,""),('plant',1,1,""),('plant',10,1,""),('rosebush',2,1,"Black roses. They smell like birthday candles.",j(13)),('rosebush',9,1,"Thorns as long as your finger. They let go of your sleeve, eventually."),
 ('fern',3,1,"Ferns, up to your knees. Something is down there."),('hosta',8,1,"A very normal plant. Suspiciously normal."),('chair',2,4,"One wicker chair with a vine sitting in it."),('birdbath',9,4,"A frozen birdbath. It's warm in here."),
 ('fern',0,5,""),('fern',11,5,""),('hosta',0,7,""),('hosta',11,7,""),('bush',1,7,""),('bush',10,7,"Something giggled in the bush.#Just a bush now.",s_(4))])
room('garage','THE GARAGE',1,13,7,'stone','brick',0,'garage',(52,30,20,13),[
 ('wheelw',0,1,"Carriage wheels. All four are flat, but only on top."),('desk',5,1,"A workbench. Someone was building a very small coffin. Or a birdhouse."),('toolb',7,1,"Every tool, in order of size, and one spoon."),('paint',9,1,"Boxes and boxes. One is labelled MORE BOXES."),('crate',10,1,"A picnic basket for thirteen, never opened."),('crate',11,1,""),('sacks',12,1,""),
 ('car',4,4,"The Mortimer motorcar. The engine is cold. The horn honks once.#Honk.",act('CAR')),('bike',10,5,"A small yellow bicycle. The bell still works."),('barrel',0,5,"It's only rainwater. Mostly."),('barrel',0,6,"")])
room('pool','THE POOL ROOM',1,14,8,'check','tilew',0,'pool',(41,44,22,12),[
 ('shelf',0,1,"Thirteen lockers. One of them rattles.|It's a rubber duck. It looks you up and down.#Thirteen lockers. The duck has gone for a swim.",j(8)),('shelf',1,1,""),('plant',2,1,"A plastic palm tree. Somebody has been watering it."),('hats',4,1,"Bathing suits, 1892. They have sleeves. And ankles."),('clothes',5,1,""),('plant',10,1,""),('sauna',12,1,"The sauna. It's still hot in there. Somebody is singing.#The sauna, nice and quiet.",s_(10)),
 ('bigpool',3,5,"",act('POOL')),('stool',1,3,"A lifeguard's stool. The whistle on it goes 'fweep', very sadly."),('chair2',12,4,""),('chair2',12,5,"This one has a tiny umbrella and a tiny drink."),('chair2',12,6,""),('birdbath',1,7,"FOOT BATH, says the sign. A frog says 'occupied'."),('barrel',0,7,"CHLORINE. The barrel is full of soup.")])
# ------------------------------------------------------------------ out the back
room('yard','THE BACK YARD',1,13,8,'grass','sky',0,'yard',(1,42,16,14),[
 ('sfount',5,4,"A stone girl pours water from a jug. Something blue shines at the bottom.#The stone girl is smiling. She wasn't before.",j(7)),
 ('willow',1,2,"The tree has a face. It's a good listener."),('blackwillow',10,2,"A swing hangs from it, going back and forth. There's no wind."),('hedge',1,5,"The hedge was cut to look like a swan. It's grown out into a bigger swan."),('hedge',2,5,""),('hedge',10,5,""),('hedge',11,5,""),
 ('rosebush',3,5,"The only red roses at Mortimer Manor. You think they're red."),('rosebush',9,5,""),('pumpkin',1,7,"A pumpkin, grinning. Nobody carved it."),('pumpkin',2,7,""),('chair',4,7,"A garden chair, facing the graves."),('chair',8,7,""),('birdbath',10,7,"Two crows are having a bath. They stop talking when you come near."),('bush',12,7,"The bush says 'shh'. A snail lives here. He pays rent.")])
room('grave','THE GRAVEYARD',1,13,8,'grass','sky',0,'yard',(1,26,16,14),[
 ('mauso',5,2,"MORTIMER, it says over the door. You knock. Somebody turns the music down."),('grave',1,4,"",act('STONE')),('grave2',3,4,"",act('STONE')),('grave',9,4,"",act('STONE')),('grave2',11,4,"",act('STONE')),
 ('grave2',1,6,"",act('STONE')),('grave',3,6,"",act('STONE')),('grave',9,6,"Knock knock.|Something knocks back.#Rest in peace. Properly, this time.",s_(5,act='STONE')),('grave2',11,6,"",act('STONE')),
 ('willow',9,2,"An old willow. It leans over the little grave like an umbrella."),('grave',11,2,"EDIE. The flowers on it are fresh.#The flowers are still fresh. They always are.",j(14,act='STONE')),('blackwillow',2,2,""),('bouquet',4,2,"A dead bouquet, and one live daisy.")])
# ------------------------------------------------------------------ cellar
room('cland','CELLAR STEPS',0,8,5,'stone','brick',1,'cellar',(40,14,14,12),[
 ('barrel',0,3,"Empty. It echoes 'hello' before you say it."),('barrel',0,4,""),('ladder',2,1,"A ladder that goes up to a brick wall."),('crate',7,4,"")]+S(0,4))
room('wine','WINE CELLAR',0,11,6,'stone','brick',1,'cellar',(55,14,20,12),[
 ('wine',1,1,"Mortimer Red, 1880 to 1892. Then the bottles are all empty."),('wine',4,1,"The good bottles. One of them is not a bottle.#Gaston would be furious.",it('FUSE')),('wine',7,1,""),
 ('barrel',2,5,"It sloshes when you're not touching it.",j(3)),('barrel',3,5,""),('barrel',5,5,"Knock knock.|Who's there?|The barrel won't say."),('barrel',7,5,""),('barrel',8,5,"")]+S(3,6,9))
room('crypt','THE CRYPT',0,10,7,'stone','brick',1,'cellar',(76,14,18,12),[
 ('altar',4,1,"Thirteen candles. Twelve are burning. The last one was blown out, like a birthday.",j(18)),('candle',3,1,""),('candle',6,1,""),('skull',0,1,"He seems happy enough."),('grave',9,1,"EDIE. But she isn't here. A card says: she liked the garden better."),
 ('coffin',2,3,"LORD MORTIMER. It says 'gone out'."),('coffin',7,3,"It isn't locked. That's worse."),('coffin',2,6,"An empty one, with a page tucked inside. The butler hides things here.#Still empty. Good.",n_(15)),('coffin',7,6,"")])
room('coal','COAL ROOM',0,8,5,'stone','brick',1,'cellar',(40,27,14,12),[
 ('sacks',0,1,"Coal. Your hands are now also coal."),('sacks',1,1,""),('sacks',2,1,""),('ladder',6,1,"A coal chute, bolted shut from the outside."),('woodp',3,4,"Firewood, cut very neatly by somebody very angry."),('woodp',5,4,"")])
room('boiler','BOILER ROOM',0,11,6,'stone','brick',1,'cellar',(55,27,20,12),[
 ('wstove',1,1,"The boiler. It groans in its sleep."),('wstove',2,1,""),('console',4,1,"THE FUSE BOX.",act('FUSEBOX')),('gears',7,1,"The big gears that pull the elevator."),('toolb',5,4,"A toolbox with a note inside, and no tools.#Still no tools.",n_(4)),('barrel',9,5,"Oil. Or something that wants you to think it's oil.",s_(6)),('barrel',10,5,"")])
room('workshop','WORKSHOP',0,8,5,'stone','brick',1,'cellar',(25,27,14,12),[
 ('desk',1,1,"A workbench with a hundred tiny coffins on it. Toy ones. You hope."),('shelf',3,1,"A cross little note.#Nails, screws, teeth.",n_(5)),('drill',5,1,"It's switched off. It turns a little anyway."),('toolb',3,3,"A toolbox. The lever handle is right on top.#It's always in the toolbox.",it('LEVER HANDLE')),('crate',0,4,"Inside: a smaller crate. Crates all the way down."),('crate',1,4,"")])
room('storage','STORAGE',0,10,6,'stone','brick',1,'cellar',(3,27,20,12),[
 ('crate',0,1,"Twelve suitcases. Every one has a name tag. Every one is still packed."),('crate',1,1,"CLARA, says the tag. There's a clean square in the dust, like somebody comes and looks at it."),('crate',2,1,""),('chest',4,1,"A trunk of circus costumes. One of them waves."),('canvases',6,1,"Portraits of people who didn't make it to the party."),('paint',8,1,"This stack of boxes has been slowly turning to face you."),('paint',9,1,""),
 ('barrel',0,5,"A barrel of doorknobs. So that's where they went."),('barrel',1,5,""),('toys',3,5,"A little girl's toys, packed very, very carefully."),('manq',5,5,"Someone put a sheet over it. Someone cut eye holes."),('crate',7,5,""),('crate',8,5,"")])
# ------------------------------------------------------------------ second floor
room('hall2','SECOND HALL',2,16,4,'runner','panel',0,'hall',(18,24,58,5),S(2,4,7,9,12,14)+[
 ('gclock',0,1,"It says ten. It's sure about it."),('picture',1,0,"A painting of this hallway. You're in it, very small, at the far end."),('couch',5,1,"A bench. Nobody has ever sat on it twice.",s_(7)),('mirror',11,1,"The you in the mirror waves first."),('plant',15,1,"A plastic plant. In 1892.")])
room('library','THE GREAT LIBRARY',2,21,12,'plank','panel',0,'library',(18,8,26,15),[
 ('books',0,1,"HOW TO HAUNT, volumes one to nine."),('books',1,1,"A book about you. The last page is torn out.#The last page is still torn out.",n_(6)),('books',2,1,"COOKING FOR THE RECENTLY DECEASED."),('books',3,1,""),('ladder',4,1,"A library ladder. Wheee."),('books',5,1,""),('books',6,1,""),('gclock',7,1,"",act('CLOCK')),
 ('hearth',9,1,"A small fire, and a hundred thousand books. Bold."),('bust',13,1,"SILENCE, says the plaque. The bust winks."),('books',14,1,"The whole shelf is one very long poem about soup."),('books',15,1,"Behind the books you can hear gears."),('books',17,1,"A book of maps. Every map is this house."),('books',18,1,"Twelve copies of the same diary."),('books',19,1,""),('books',20,1,""),
 ('books',1,5,"The aisle goes on longer than it should."),('books',2,5,"It's a fake book. There's a box inside!#Still a fake book.",j(9)),('books',4,5,"FISHING WITH THE DEAD, by a very patient man."),('books',5,5,""),('books',15,5,""),('books',16,5,""),('books',18,5,"Empty, except for one shoe."),('books',19,5,""),
 ('books',1,10,""),('books',2,10,"A book that's just the word 'boo', nine hundred times."),('books',4,10,""),('books',5,10,""),('books',15,10,""),('books',16,10,"This shelf is holding its breath."),('books',18,10,""),('books',19,10,""),
 ('rug63',7,8,"",dict(flat=1)),('arml',8,3,"A reading chair. The book on it turns its own pages."),('armr',12,3,"A reading chair, still warm."),('work3',9,7,"A reading lamp, still lit. A page marked with a bone."),('chairb',10,8,""),('globe',7,11,"It spins to a small town in Ontario, and stops."),('globe',13,11,"")])
room('study','SECRET STUDY',2,9,6,'plank','panel',0,'library',(30,0,14,7),[
 ('safe',1,1,"",act('SAFE')),('books',3,1,"Every book in here is about the same little girl."),('books',4,1,""),('books',5,1,""),('easel',7,1,"A sheet of music sits on the easel.#An empty easel.",it('SHEET MUSIC')),('rug43',3,4,"",dict(flat=1)),
 ('desk',3,3,"Lady Mortimer's own desk. The ink is still wet.#The ink will not dry.",n_(7)),('cryst',0,4,"A crystal ball. It shows the back of your head."),('skull',8,4,"He's wearing reading glasses.",j(19))]+S(0,8))
room('music','MUSIC ROOM',2,13,7,'plank','paper',0,'music',(45,10,16,13),[
 ('piano',1,1,"",act('PIANO')),('portrait',4,0,"",p_(5)),('organ',5,1,"The great organ breathes in as you walk past."),('guitar',9,1,"Every string is a grey hair."),('tuba',10,1,"A tuba, with a bat in it. The bat is a good player.",j(5)),('drums',11,1,"Ba dum tss.|You didn't touch them."),
 ('chairb',3,4,"Rows of chairs. They were all facing the other way."),('chairb',4,4,""),('chairb',8,4,""),('chairb',9,4,"A program on the seat. TONIGHT: YOU."),('chairb',3,6,""),('chairb',4,6,""),('chairb',8,6,""),('chairb',9,6,"")])
room('bath','THE BATHROOM',2,9,6,'check','tilew',0,'bath',(18,30,16,11),[
 ('window',1,0,""),('bath3',1,3,"",act('TUB')),('stool',4,3,"A bath stool with wet footprints leading away from it."),('basin',6,1,"There's a letter stuck to the mirror.#You look tired. So does your reflection. It yawns first.",n_(9)),('toilet',7,1,"You flush it. Somewhere far below, someone says 'hey'."),('shelf',8,1,"Perfume. EAU DE GRAVE."),('plant',0,5,""),('plant',8,5,"")])
room('bridal','BRIDAL ROOM',2,10,7,'plank','paper',0,'bed',(35,30,17,11),[
 ('bouquet',3,1,"The bouquet turns to face you."),('bigbed2',4,3,"The bed is made. There's rice on the pillow."),('candle',6,1,""),('mirror',7,1,"",act('MIRROR')),('portrait',8,0,"",p_(3)),('wardrobe',9,1,"A long white dress. It's breathing."),
 ('chesto',4,4,"A hope chest. There isn't any left.",s_(8)),('rug43',3,6,"",dict(flat=1))])
room('gallery','THE GALLERY',2,12,6,'tile','panel',0,'hall',(53,30,23,11),[
 ('portrait',2,0,"",p_(1)),('portrait',4,0,"",p_(7)),('portrait',7,0,"",p_(9)),('portrait',9,0,"",p_(10)),('case2',5,1,"Tiny bones, labelled LEFTOVERS."),('statue',5,4,"A statue pointing at the ceiling. You look up. It giggles."),('bust',2,4,"A bust with a card hung round its neck.#A bust. Its eyes follow you, politely.",n_(8)),('bust',9,4,"It has your ears.")]+S(3,8))
room('linen','LINEN CLOSET',2,5,4,'plank','paper',0,'bed',(9,24,8,5),[
 ('shelf',0,1,""),('shelf',1,1,"Sheets. So many sheets. One of them has eyes.#Now they're just sheets.",s_(9)),('wardrobe',2,1,"Towels, folded into swans. The swans hiss."),('shelf',3,1,"")])
# ------------------------------------------------------------------ third floor
room('hall3','THIRD HALL',3,16,4,'runner','panel',0,'hall',(18,24,58,5),S(1,3,6,8,12,14)+[
 ('cage',0,1,"An empty birdcage. It sings."),('armour',4,1,"It has a feather duster. It's halfway through a job."),('armour',5,1,""),('picture',10,0,"A painting of the sea. It's dripping."),('rockh',14,3,"A rocking horse, rocking. It stops when you look.")])
room('ladybed',"LADY M'S ROOM",3,13,8,'plank','paper',0,'bed',(18,10,20,13),[
 ('wardrobe',0,1,"A long row of black dresses, and one little yellow one.",j(17)),('dresser',1,1,"A letter in the top drawer. It has a stamp, but it was never sent.#Gloves. Dozens of left gloves.",n_(12)),('mirror',2,1,"The mirror is covered with a cloth. You leave it on."),('window',3,0,""),('candle',4,1,""),('bigbed3',5,3,"Black sheets. One side has never been slept in."),('candle',8,1,""),
 ('hearth',9,1,"The fire is black. It's cold when you stand close."),('gclock',12,1,"It stopped at midnight. Somebody was holding on to it."),('rug63',3,6,"",dict(flat=1)),('armr',11,3,"She sat here, looking at the door."),('bouquet',6,5,"The card says 'Get well soon, Edie'."),('plant',0,7,""),('plant',12,7,"")])
room('nursery','THE NURSERY',3,12,7,'plank','stars',0,'nursery',(39,10,18,13),[
 ('cradle',0,1,"It rocks by itself. Shhh."),('dollh',2,1,"A doll's house. It's this house. There's a tiny you in the nursery."),('portrait',5,0,"",p_(4)),('window',7,0,""),('sbed',8,3,"Two beds. Both of them just moved over to make room."),('window',9,0,""),('sbed',10,3,""),
 ('rug43',4,5,"",dict(flat=1)),('trains',4,5,"The little train goes round and round. Something small waves from the window."),('toys',2,4,"",act('MUSICBOX')),('teddy',8,4,"Hug the bear?|The bear hugs back."),('blocks',10,4,"The blocks spell H E L O.|The horse ate the other L.",j(11)),('rockh',0,6,"A rocking horse with real teeth.")])
room('maid',"MAID'S ROOM",3,8,6,'plank','paper',0,'bed',(18,30,16,11),[
 ('sbed',0,3,"The neatest bed in the house."),('dresser',1,1,"Pinned to it: a warning.#Six aprons and a hammer.",n_(10)),('basin',5,1,"Spotless. Rose was good at her job."),('washer',6,1,"A washing machine. It's going round and round with nothing in it but a laugh."),('shelf',7,1,""),('bowl',5,3,"",act('BOWL')),('chair',2,4,"")])
room('sewing','SEWING ROOM',3,9,6,'plank','paper',0,'bed',(35,30,16,11),[
 ('loom',0,1,"The loom is weaving your name. It's spelled it wrong."),('manq',4,1,"A dressmaker's dummy. It leans in."),('manq',5,1,""),('manq',6,1,""),('dresser',8,1,"Pins, buttons, and a little winding key.#Pins and buttons.",it('WINDING KEY')),('work3',3,4,"Half a sweater, for something with six arms."),('sacks',0,5,"Wool. It purrs.",j(21)),('sacks',8,5,"")])
room('trophy','TROPHY ROOM',3,12,7,'plank','panel',0,'trophy',(52,30,24,11),[
 ('trophy',1,1,""),('trophy',2,1,""),('case2',3,1,"Butterflies. One of them is only resting."),('moosehd',5,1,"",act('MOOSE')),('portrait',8,0,"",p_(6)),('horse',9,1,"A stuffed horse. Its tail swishes."),('trophy',11,1,""),
 ('rug43',4,4,"",dict(flat=1)),('arml',3,3,"A leather chair full of holes."),('armr',8,3,""),('tank',1,6,"The fish are painted on. One of them blinks."),('plant',11,6,"")])
room('smoking','SMOKING ROOM',3,11,7,'plank','paper',0,'library',(1,20,16,13),[
 ('globe',0,1,"It opens up. There's a tiny bar inside."),('portrait',2,0,"",p_(11)),('hearth',4,1,"The smoke goes down instead of up."),('goods',8,1,"Whisky older than you, and it knows it.",s_(11)),('goods',9,1,""),('arml',3,3,""),('armr',7,3,"Under the cushion: a cigar box lid.#Crumbs and a glass eye.",n_(11)),('pool',4,6,"Every ball is the eight ball."),('plant',0,6,"")])
# ------------------------------------------------------------------ attic
room('attic','THE ATTIC',4,10,5,'plank','beams',1,'attic',(40,14,20,13),[
 ('crate',0,1,""),('crate',1,1,""),('manq',3,1,"It's wearing your coat.|You check. You're still wearing your coat."),('canvases',5,1,"Paintings of the garden, one for every spring. The last one has nobody in it."),('chest',6,1,"Love letters from a very shy ghost."),('barrel',0,4,""),('barrel',1,4,"")])
room('store','TOY STORE ROOM',4,9,5,'plank','beams',1,'attic',(19,14,20,13),[
 ('toys',0,1,"They were lined up in a row. Now they're a bit closer."),('toys',1,1,""),('dollh',3,1,"A doll's house for the dolls in the other doll's house."),('toys',6,1,""),('cage',7,1,"Something small slept here, and liked it."),('chest',3,3,"A toy chest. There's a big brass clapper under the dolls.#The dolls look relieved.",it('BELL CLAPPER')),('teddy',5,3,"A bear with a letter pinned to it.#You pin the bear's ear back on. You're welcome, bear.",n_(13))])
room('observ','STAR ROOM',4,9,6,'plank','glass',0,'attic',(61,14,18,13),[
 ('globe',1,1,"A globe of the moon. Someone has marked a good picnic spot."),('tele',4,2,"",act('TELE')),('desk',6,1,"Star charts. One new star is labelled EDIE.",j(23)),('rug43',3,4,"",dict(flat=1)),('stool',3,4,"Two stools, side by side."),('stool',5,4,"The smaller one is still spinning.")])
room('bell','BELL TOWER',4,8,6,'plank','beams',0,'attic',(40,28,20,12),[
 ('belfry',3,2,"",act('TOWERBELL')),('ladder',7,1,"It's a long way down. Something down there waves."),('nest',0,0,"Bats, all asleep. One is wearing a tiny nightcap.")])
# ------------------------------------------------------------------ the floor with no number
room('mhall','MIRROR HALL',5,14,4,'runner','panel',0,'hall',(30,20,44,6),[
 ('mirror',2,1,"In this one you're old. You look happy."),('mirror',4,1,"In this one you're a dog. A good one."),('mirror',6,1,"In this one you're not there."),('mirror',8,1,"In this one a girl stands beside you. She waves."),('mirror',10,1,"In this one the house is full of light.")]+S(1,3,5,7,9,11))
room('seance','THE LOST ROOM',5,9,6,'plank','stars',0,'nursery',(30,27,20,12),[
 ('sbed',1,3,"A small bed. The blanket is tucked in."),('window',5,0,""),('dresser',7,1,"Thirteen candles in a drawer, never used."),('rug43',3,4,"",dict(flat=1)),('rtable',4,4,"A little table with a letter on it. It says GOOD NIGHT.#It's safe with you.",n_(14)),('teddy',2,3,"The best bear in the house.")])
room('treasury','THE TREASURY',5,9,6,'tile','panel',0,'hall',(54,27,20,12),[
 ('vault',3,1,"The Mortimer vault, wide open."),('coins',2,1,"So much gold. It's yours now, you know."),('coins',6,1,""),('coins',0,5,"You roll in it a little. Nobody saw."),('coins',8,5,""),('throne',4,4,"",act('THRONE'))])
# ------------------------------------------------------------------ east wing
room('east','THE LONG HALL',6,16,4,'runner','panel',1,'hall',(8,20,44,6),[
 ('armour',3,1,"Its visor lifts. There's a mouse in there, waving you back."),('armour',7,1,"It points at the door behind you."),('armour',11,1,"It's shaking its head.")]+S(1,5,9,13))
room('ante','THE LAST DOOR',6,9,6,'tile','panel',1,'hall',(53,16,18,14),[
 ('statue',1,4,"The statue is covering its eyes."),('statue',6,4,"This one is covering its ears."),('bouquet',4,1,"White lilies. The card says WELCOME HOME, EDIE.")])
room('ballroom','THE BALLROOM',6,15,9,'tile','panel',0,'ball',(72,10,40,26),[
 ('window',1,0,""),('window',3,0,""),('candle',5,1,""),('organ',6,1,"It plays one long note, very quietly, and waits."),('candle',9,1,""),('window',11,0,""),('window',13,0,""),
 ('chair',4,3,"A name card: PIKE. He carved his initials."),('chair',6,3,""),('chair',8,3,""),('chair',10,3,"A name card: FINCH. The only clean plate."),('ltable9',3,5,"",act('TABLE')),('arml',2,4,"Taken."),('armr',12,4,"",act('TABLE')),
 ('chairb',4,6,""),('chairb',6,6,""),('chairb',8,6,""),('chairb',10,6,""),('candle',1,7,"Thirteen candles. Twelve are lit."),('candle',13,7,"It leans toward you.")])
# ------------------------------------------------------------------ doors. sides: u d l r. locks: an item, or something that has to have happened
door('foyer','l',4,'hall1','r',2)
door('hall1','u',2,'parlour','d',5);door('hall1','u',6,'dining','d',6);door('hall1','u',11,'cloak','d',3)
door('hall1','d',3,'conserv','u',5);door('conserv','r',3,'pool','l',5);door('conserv','l',3,'yard','r',4);door('yard','u',6,'grave','d',6,'IRON KEY');door('hall1','d',9,'kitchen','u',12);door('hall1','d',14,'garage','u',3)
door('kitchen','l',3,'pantry','r',3)
door('kitchen','r',4,'cland','u',1,'CELLAR KEY')
door('cland','r',2,'wine','l',2);door('wine','r',2,'crypt','l',2,'IRON KEY');door('cland','d',4,'coal','u',4);door('coal','r',2,'boiler','l',3);door('coal','l',2,'workshop','r',2);door('workshop','l',2,'storage','r',2)
door('hall2','u',3,'library','d',10);door('library','u',16,'study','d',4,'@STUDY',1);door('hall2','u',8,'music','d',6)
door('hall2','d',3,'bath','u',4);door('hall2','d',8,'bridal','u',1,'SILVER KEY');door('hall2','d',13,'gallery','u',0);door('hall2','l',2,'linen','r',2)
door('hall3','u',2,'ladybed','d',6);door('hall3','u',7,'nursery','d',5);door('hall3','d',3,'maid','u',3);door('hall3','d',8,'sewing','u',3);door('hall3','d',12,'trophy','u',0);door('hall3','l',2,'smoking','r',3)
door('attic','l',2,'store','r',2);door('attic','r',2,'observ','l',2);door('attic','d',4,'bell','u',5)
door('mhall','d',3,'seance','u',3);door('mhall','d',9,'treasury','u',1,'@TREAS')
door('foyer','r',4,'east','l',2,'@EASTOPEN',2)
door('east','r',2,'ante','l',2);door('ante','r',2,'ballroom','l',4,'@ANTE',2)
LIFT=dict(cland=('u',6),foyer=('u',10),hall2=('u',13),hall3=('u',13),attic=('u',8),mhall=('u',13))
# what the POOM says about everything it catches: 8 big ghosts, Old Nibbles, then the 12 little spirits
BIO=[('COOK',"He cooked the last dinner. He never stopped cooking it."),('SHOWMAN',"Clara sang and he played. He remembers every note now."),('BRIDE',"She said yes to William. She's saving him a dance."),('HUNTER',"Very loud, and very kind. Never hit anything in his life."),('CAT',"She never forgot a thing. She just wasn't telling."),('TWINS',"They knew where Edie was hiding the whole time."),('BUTLER',"He kept the house running, and kept all its secrets."),('LADY OF THE HOUSE',"She was never angry. Only sad, very loudly."),('POOL MONSTER',"Not a guest. He came with the pool. Loves ducks."),
('LITTLE SPIRIT',"Sneezes near flowers. Bless him."),('LITTLE SPIRIT',"The cold spot on the couch. That was him."),('LITTLE SPIRIT',"Owns thirty hats. Wears one."),('LITTLE SPIRIT',"Mostly flour. Leaves white footprints."),('LITTLE SPIRIT',"Laughs at everything. Even you."),('LITTLE SPIRIT',"Knocks first. Very well brought up."),('LITTLE SPIRIT',"Slippery. Smells of lamp oil."),('LITTLE SPIRIT',"Sat on that bench for a hundred years."),('LITTLE SPIRIT',"Wanted to be a bride too, just for a day."),('LITTLE SPIRIT',"A sheet with eyes. The classic."),('LITTLE SPIRIT',"Sings in the sauna. Only knows one song."),('LITTLE SPIRIT',"Hic. Pardon. Hic.")]
# what Edie says when you tune her in, and what to do next
HINTS=[('CASE',"COLD . . . STOOL . . . FOYER","Look at the little stool, by the front door."),('COATS',"WARMER . . . COATS","The note says it's asleep with the coats."),('GEAR',"HOT . . . DINNER . . . TABLE","The note says it went to dinner."),('DBELL',"RING . . . MY . . . BELL","Somebody wants his dinner bell rung. It's on the big table in the dining room."),('G:CHEF',"WHO . . . RANG","Chef Gaston came for his bell. He's in the kitchen."),
('I:FUSE',"FUSE . . . GOOD . . . BOTTLES","Find a fuse in the wine cellar."),('I:LEVER HANDLE',"HANDLE . . . TOOLBOX . . . ALWAYS","Find the lever handle in the workshop."),('POWER',"DARK . . . FIX . . . THE . . . BOX","Fix the fuse box in the boiler room."),
('STUDY',"ONE . . . CLOCK . . . IS . . . WRONG","Set the library clock to twelve."),('I:SHEET MUSIC',"WHO . . . HAS . . . MY . . . SONG","The maestro lost his sheet music. It's in the secret study."),('G:MAESTRO',"PLAY . . . IT . . . FOR . . . HIM","Play the sheet music on the piano."),('SAFE',"SAFE . . . WHEN . . . WAS . . . DINNER","The study safe. What year was the dinner?"),('RING',"WASHED . . . MY . . . HANDS . . . LOST . . . MY . . . RING","Violet's wedding ring went down the bath drain. Pull the plug."),('G:BRIDE',"GIVE . . . IT . . . BACK . . . MIRROR","Take the ring to the mirror in the bridal room."),
('I:WINDING KEY',"BUTTONS . . . PINS . . . OUR . . . KEY","The twins lost their winding key. It's in the sewing room."),('G:TWINS',"WIND . . . IT . . . UP","Wind the music box in the nursery."),('I:STAR SEAL',"SPLASH . . . POOL . . . DEEP . . . END","The twins threw their coin in the pool."),('I:FISH',"MEOW . . . HUNGRY . . . MEOW . . . FISH","The cat wants her fish. It's in the pantry."),('G:CAT',"MEOW . . . BOWL . . . MEOW","Put the fish in the bowl in the maid's room."),
('I:BELL CLAPPER',"THE . . . TOWER . . . HAS . . . NO . . . VOICE","The butler only comes for the tower bell. Its clapper fell off, out of the window. It's on the roof."),('BELL',"RING . . . IT . . . LOUD","Ring the bell in the bell tower."),('G:BUTLER',"DINING . . . HE . . . ALWAYS . . . COMES","The butler is waiting in the dining room."),
('RELIT',"DARK . . . AGAIN . . . FUSE . . . BOX","The power is out! Go down to the fuse box."),('G:COLONEL',"WHO . . . HAS . . . MY . . . HORN","The Colonel lost his hunting horn. It's in the trophy room. Blow it."),('I:MOON SEAL',"VIOLET . . . UNDER . . . HER . . . NAME","Violet's coin is buried at her grave."),('EASTOPEN',"EIGHT . . . COINS . . . FOYER","Feed the eight coins to the big door in the foyer."),('ANTE',"NOT . . . ALONE . . . LAST . . . DOOR","Clear the room before the ballroom."),('END',"SHE . . . IS . . . WAITING","Meet Lady Mortimer in the ballroom."),('',"WELCOME . . . HOME . . . JAY","The house is yours. Find what's left.")]
# what he works out from the call. the straight answer only comes if he asks again
CLUE={'I:FUSE':"The house needs a fuse. Finch hid the spare one. Where would a butler keep the good bottles?",
'I:LEVER HANDLE':"The big lever is missing its handle. Somebody always puts it back where the tools live.",
'STUDY':"Every clock in this house stopped at midnight. Except for one, and it's surrounded by books.",
'I:SHEET MUSIC':"Somebody wants his song back. It's in a room with a secret way in. You've been there.",
'SAFE':"A safe with four numbers on it. When was that dinner, again?",
'RING':"Somebody took off her ring to wash. Where does the water go?",
'I:WINDING KEY':"Two voices, and a music box that won't wind. Look where the pins and buttons are.",
'I:STAR SEAL':"The twins threw their coin, and it went SPLASH.",
'I:FISH':"Somebody down the hall is hungry, and she only says meow. She'd want something cold, and not very fresh.",
'I:BELL CLAPPER':"The bell in the tower has lost its DING. It fell out of the window, and it never hit the ground.",
'G:COLONEL':"Somebody wants his horn back. Somebody else, with very big antlers, is wearing it.",
'I:MOON SEAL':"Violet took her coin with her. Her name is out back, on a stone."}
SEC=[('foyer', 0, -70, -6, 'COUNT THE CHAIRS', "A little drawer, right behind the bust's ear. There's a ruby in it!"), ('kitchen', 2, 72, 4, 'NOT THE SOUP!', 'One loose brick. One warm ruby.'), ('workshop', 4, -62, 6, 'IT IS IN THE BOX', 'A box inside a box inside a box, and a ruby inside that.'), ('cloak', 6, 66, -4, 'TOO MANY COATS', 'A pocket with a hole in it, and a sapphire down in the lining.'), ('bath', 10, -76, 2, 'BEHIND YOU', 'You look behind you. Nothing. You look back. A sapphire.'), ('parlour', 12, 80, -6, 'WHO SAT HERE', 'The wallpaper peels back, politely. An emerald.'), ('bridal', 15, -58, -2, 'I SAID YES', 'A tiny door, just big enough for a hand. An emerald.'), ('gallery', 16, 78, 3, 'THEY BLINK', 'Behind the frame, a hook. On the hook, an emerald.'), ('ladybed', 20, -82, -4, 'COME HOME EDIE', "She wrote it over and over. There's a diamond where she stopped."), ('attic', 22, 64, 5, 'ONE MORE SPRING', 'Between two beams, wrapped in a little scarf: a diamond.'), ('library', -1, 70, -5, '12 12 12 12', 'TWELVE. All the clocks stopped at midnight. Maybe one of them would like to start again.'), ('study', -1, -68, 3, '18 9 2', 'Numbers, right above the safe. 1, 8, 9, 2.')]
# once the house is his, some things have something new to say
NEWTXT=[('foyer','htab',"Fresh flowers, and a card: 'Thank you for finding me. - Edie'"),('foyer','gclock',"Tick, tock. It's a minute past midnight."),('foyer','stairs',"The grand stairs. They used to creak. Now they hum."),('foyer','stool',"The little stool by the door. There's a purple crayon on it, in case you want to write back."),
('parlour','sofab',"All the cushions are warm."),('dining','ltable7',"A long table, set for friends. Thirteen is just a number."),('cloak','hats',"Thirteen coats, thirteen hats, and yours. Nobody's going anywhere."),('kitchen','range',"Fresh soup. It needs nothing at all."),
('conserv','fountain',"The fountain works. It sounds just like it did when it didn't."),('conserv','rosebush',"Red roses. They smell like birthday cake."),('yard','rosebush',"The red roses. They're definitely red."),('yard','willow',"The tree is smiling. It always was. You just couldn't see it."),('library','work3',"A big desk, all yours. You put your feet up on it."),
('ladybed','gclock',"It's going forwards."),('ladybed','bigbed3',"White sheets. The curtains are open."),('nursery','cradle',"It's perfectly still. Aww."),('clara','desk',"The letters to Edie. All of them open now. She's read every one, twice."),('nursery','sbed',"Two little beds, not made at all. Somebody's been jumping on them."),('attic','canvases',"Paintings of the garden, one for every spring. There's a new one. It has a girl in it, waving."),('ballroom','ltable9',"Thirteen chairs, and not one of them wants you.")]
SPIRITNAME=['SPROUT','CUSHION','HATTIE','PUFF','GIGGLES','KNOCKS','SLICK','BENCHY','VEIL','SHEETS','SUDS','TIPSY']
CUSTOM={'stairs':(3,2,1),'portrait':(1,1,1),'picture':(1,1,1),'sconce':(1,1,1),'window':(1,1,1),'bowl':(1,1,1),'nest':(1,1,1),'car':(4,2,1),'sfount':(3,2,1),'mauso':(3,2,2),'bigpool':(7,3,3),'hearth':(3,1,1),'htab':(3,1,1),'ltable7':(7,2,2),'ltable9':(9,2,2),'work5':(5,2,2),'work3':(3,1,1),'sideb':(3,1,1),'platerack':(3,1,1),'range':(3,1,1),'sofab':(3,1,1),'arml':(1,1,1),'armr':(1,1,1),'chairb':(1,1,1),'bigbed2':(2,3,3),'bigbed3':(3,3,3),'sbed':(1,3,3),'bath3':(3,1,1),'rug43':(4,3,1),'rug63':(6,3,1),'bigcar':(7,2,2),'banner':(1,1,1),'shield':(1,1,1),'gdoor':(4,1,1),'pegs':(3,1,1),'tires':(1,1,1),'carmat':(9,4,1),'fscreen':(2,1,1),'bear':(2,1,1),'harp':(1,1,1),'bench':(2,1,1),'theatre':(3,1,1),'coalp':(4,2,1),'chute':(2,1,1),'rails':(7,1,1),'minecart':(2,1,1),'dsheet':(2,1,1),'dsheet1':(1,1,1),'oculus':(2,1,1),'moonb':(3,3,1),'gramo':(1,1,1),'cases':(2,1,1),'srack':(3,1,1)}
def size(k):
    if k in CUSTOM:return CUSTOM[k]
    q=SP[k];return (q['w']+15)//16,(q['h']+15)//16,q['s'] or 1
from grow import grow
FIX={}
at=grow(R,T,D,LIFT,size,FIX)
exec(open('tools/more.py').read());exec(open('tools/big.py').read())      # everything new that went into the new space
PT=dict(FOYER_IN=at('foyer',6,7),FOYER_WAKE=at('foyer',6,3),SNEEZE=at('hall1',1,2),ANTE_A=at('ante',4,2),ANTE_B=at('ante',3,2),ANTE_C=at('ante',5,2),POOL_L=at('pool',5,5),POOL_R=at('pool',8,5),DIG=at('grave',3,5),PATH_Y=at('yard',6,5),PATH_G=at('grave',6,3),
 G1=at('kitchen',10,3),G2=at('music',6,3),G3=at('bridal',7,3),G4=at('trophy',6,3),G5=at('maid',3,3),G6=at('nursery',6,3),G7=at('dining',6,2),G8=at('ballroom',7,2),N1=at('foyer',6,2),N2=at('dining',9,2),N3=at('library',11,2),N4=at('conserv',6,2),N5=at('yard',8,2),HAND1=at('grave',1,4),HAND2=at('grave',11,4),HAND3=at('grave',3,6))
PT.update(MOVED)
if __name__=='__main__':
    err=[];RI={r['id']:i for i,r in enumerate(R)}
    solid={i:set() for i in range(len(R))};top={}
    for i,t in enumerate(T):
        r=R[t['room']];w,h,s=size(t['spr']);t['w']=w;t['s']=0 if t.get('flat') else s
        for a in range(w):
            for b in range(max(1,t['s'])):
                c=(t['x']+a,t['y']-b)
                if t.get('flat'):continue
                if c in solid[t['room']]:err.append('overlap %s %s at %s'%(r['id'],t['spr'],c))
                if not(0<=c[0]<r['w'] and (c[1]==0 if t['y']==0 else 1<=c[1]<r['h'])):err.append('outside %s %s %s'%(r['id'],t['spr'],c))
                solid[t['room']].add(c)
    for k,v in NOGO.items():
        for c in v:
            if c not in solid[RI[k]]:solid[RI[k]].add(c)
    ex={i:[] for i in range(len(R))};inn=lambda r,s,p:dict(u=(p,DROW.get((r['id'],s,p),1)),d=(p,DROW.get((r['id'],s,p),r['h']-1)),l=(0,p),r=(r['w']-1,p))[s]
    LD=[(k,)+v for k,v in LIFT.items()]
    for a,sa,pa,b,sb,pb,l,look in D:
        ex[RI[a]].append((sa,pa,RI[b],sb,pb,l));ex[RI[b]].append((sb,pb,RI[a],sa,pa,l))
    for k,s,p in LD:ex[RI[k]].append((s,p,None,None,None,None))
    for i,r in enumerate(R):
        for e in ex[i]:
            c=inn(r,e[0],e[1])
            if c in solid[i]:err.append('door blocked %s %s%d'%(r['id'],e[0],e[1]))
            if e[0]=='u' and (e[1],0) in solid[i]:err.append('wall thing on door %s %d'%(r['id'],e[1]))
        st=inn(r,*ex[i][0][:2]);seen={st};q=[st]
        while q:
            x,y=q.pop()
            for a,b in((1,0),(-1,0),(0,1),(0,-1)):
                c=(x+a,y+b)
                if c not in seen and c not in solid[i] and 0<=c[0]<r['w'] and 1<=c[1]<r['h']:seen.add(c);q.append(c)
        for e in ex[i]:
            if inn(r,e[0],e[1]) not in seen:err.append('door not reachable %s %s%d'%(r['id'],e[0],e[1]))
        for t in T:
            if t['room']!=i or t.get('flat') or (not t['text'] and 'act' not in t and 'p' not in t):continue
            cs=[(t['x']+a,t['y']-b) for a in range(t['w']) for b in range(max(1,t['s']))]
            if not any((c[0]+a,c[1]+b) in seen for c in cs for a,b in((1,0),(-1,0),(0,1),(0,-1))):err.append('cannot reach %s %s'%(r['id'],t['spr']))
    for k,n in(('n',16),('sp',12),('p',12)):
        g=sorted(t[k] for t in T if k in t)
        if g!=list(range(n)):err.append('%s: missing %s double %s'%(k,sorted(set(range(n))-set(g)),[x for x in set(g) if g.count(x)>1]))
    src=[t['k'] for t in T if 'k' in t];GIVEN=['CELLAR KEY','SILVER KEY','BUTTON 3','WEDDING RING','ATTIC KEY','IRON KEY','MOON SEAL','SUN SEAL','STAR SEAL']
    if sorted(src+GIVEN)!=sorted(ITEMS):err.append('items %s'%(set(ITEMS)^set(src+GIVEN)))
    if sorted([t['j'] for t in T if 'j' in t]+[q[1] for q in SEC if q[1]>=0])!=list(range(24)):err.append('jewels')
    print(len(R),'rooms',len(T),'things',len(D),'doors');print('\n'.join(err) or 'the house is sound')
    if err:sys.exit(1)
    # ---- pictures: a mask, how it looks in the dark, how it looks in the light. columns of bits, one dot of black all round
    names=sorted({t['spr'] for t in T if t['spr'] in SP}|{'up'});SI={n:i for i,n in enumerate(names)};CI={n:200+i for i,n in enumerate(CUSTOM)};cols=[];meta=[]
    def conv(q):
        w,h=q['w'],q['h'];p=[[9]*(w+2) for _ in range(h+2)]
        for y in range(h):
            for x in range(w):p[y+1][x+1]=q['p'][y*w+x]
        g=lambda x,y:p[y][x] if 0<=x<w+2 and 0<=y<h+2 else 9;out=[]
        for x in range(w+2):
            m=dk=lt=0
            for y in range(h+2):
                v=g(x,y);near=[g(x+a,y+b) for a in(-1,0,1) for b in(-1,0,1)]
                if v==9:
                    if any(u!=9 for u in near):m|=1<<y
                    continue
                m|=1<<y;edge=9 in(g(x-1,y),g(x+1,y),g(x,y-1),g(x,y+1));ln=v==3 and not edge and 0 not in near and sum(u!=3 for u in near)>=4
                if edge or ln or v==0:dk|=1<<y
                if v==0 or v==1 and not((x%2==0) and (y%2==0)) or v==2 and (x+y)%2:lt|=1<<y
            out.append((m,dk,lt))
        return w,h,out
    for n in names:
        w,h,o=conv(SP[n]);meta.append((n,w,h,len(cols)));cols+=[tuple(v&(1<<64)-1 for v in c) for c in o]
    esc=lambda s:'"'+s.replace('\\','\\\\').replace('"','\\"')+'"';F=open('main/world.h','w');P=lambda *a:print(*a,file=F)
    P('// made by tools/world.py: the house, everything in it, and every word. By Jay Chugstein. MIT License.\n#pragma once\n#include <stdint.h>')
    P('enum { '+', '.join('SP_%s = %d'%(n.upper(),i) for n,i in list(SI.items())+list(CI.items()))+' };');P('typedef struct { uint8_t w, h; uint16_t at; } spr_t; static const spr_t SPR[%d] = {%s};'%(len(meta),','.join('{%d,%d,%d}'%(w,h,a) for _,w,h,a in meta)))
    P('static const uint64_t SPX[%d][3] = {%s};'%(len(cols),','.join('{0x%xull,0x%xull,0x%xull}'%c for c in cols)))
    P('enum { '+', '.join('I_'+re.sub(r'\W','_',n) for n in ITEMS)+', ITEMS_N };');P('enum { '+', '.join('E_'+n for n in EV)+', EV_N };');P('enum { '+', '.join('G_'+n for n in GH)+', G_N };')
    acts=sorted({t['act'] for t in T if 'act' in t});AI={a:i+1 for i,a in enumerate(acts)};P('enum { A_NONE, '+', '.join('A_'+a for a in acts)+' };')
    fl=['plank','tile','runner','check','dirt','stone','grass'];wl=['paper','panel','tilew','glass','brick','stars','beams','sky'];th=['hall','kitchen','garden','cellar','library','music','bath','bed','nursery','trophy','attic','ball','garage','yard','pool']
    for p,l in(('FL_',fl),('WL_',wl),('TH_',th)):P('enum { '+', '.join(p+x.upper() for x in l)+' };')
    P('enum { '+', '.join('R_'+r['id'].upper() for r in R)+', ROOMS_N };')
    P('typedef struct { const char *name; uint8_t fl, w, h, floor, wall, dark, theme, mx, my, mw, mh; int8_t lift; uint16_t t0, tn; } room_t;\nstatic const room_t ROOM[ROOMS_N] = {');t0=0
    for i,r in enumerate(R):
        n=sum(t['room']==i for t in T);P(' {%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d},'%((esc(r['name']),r['fl'],r['w'],r['h'],fl.index(r['floor']),wl.index(r['wall']),r['dark'],th.index(r['theme']))+r['map']+(LIFT[r['id']][1] if r['id'] in LIFT else -1,t0,n)));t0+=n
    P('};\nenum { H_NONE, H_JEWEL, H_NOTE, H_ITEM, H_SPIRIT, H_PORTRAIT, H_KEEP };\ntypedef struct { uint16_t spr; uint8_t x, y, w, s, act, has, id; const char *say; } thing_t;\nstatic const thing_t THING[%d] = {'%len(T))
    NI=[]
    for r,sp,x in NEWTXT:
        q=[i for i,t in enumerate(T) if R[t['room']]['id']==r and t['spr']==sp and (t['text'] or 'act' in t)];assert q,(r,sp);NI.append((q[0],x))
    from keep_say import KEEP_SAY;used=set()
    for t in T:
        if not any(q in t for q in ('act','j','n','k','sp','p','keep')) and t['text']:
            if t['text'] in KEEP_SAY:used.add(t['text'])
            else:t['text']=''
    assert used==KEEP_SAY,KEEP_SAY-used
    for t in T:
        has,id=(1,t['j']) if 'j' in t else (2,t['n']) if 'n' in t else (3,IT[t['k']]) if 'k' in t else (4,t['sp']) if 'sp' in t else (5,t['p']) if 'p' in t else (6,t['keep']) if 'keep' in t else (0,0)
        P(' {%d,%d,%d,%d,%d,%d,%d,%d,%s},'%(SI.get(t['spr'],CI.get(t['spr'])),t['x'],t['y'],t['w'],t['s'],AI.get(t.get('act'),0),has,id,esc(t['text'])))
    P('};\n#define THINGS_N %d\nenum { S_U, S_D, S_L, S_R };\ntypedef struct { uint8_t a, sa, pa, b, sb, pb; int8_t lock; uint8_t look; } door_t;      // lock: -1 none, under 32 an item, 32 and up something that has to have happened\nstatic const door_t DOOR[%d] = {'%(len(T),len(D)))
    for a,sa,pa,b,sb,pb,l,look in D:P(' {%d,%d,%d,%d,%d,%d,%d,%d},'%(RI[a],'udlr'.index(sa),pa,RI[b],'udlr'.index(sb),pb,-1 if l is None else 32+EI[l[1:]] if l[0]=='@' else IT[l],look))
    P('};\n#define DOORS_N %d'%len(D))
    for n,l in(('ITEM',ITEMS),('ITEM_SAY',ITXT),('JEWEL',JEWELS),('NOTE',NOTES),('NOTE_T',NTITLE),('FLOOR',FL),('SPIRIT_N',SPIRITNAME)):P('static const char *const %s[] = {%s};'%(n,','.join(map(esc,l))))
    P('static const char *const PORT[][2] = {%s};'%','.join('{%s,%s}'%(esc(a),esc(b)) for a,b in PORT))
    def hk(s):return (0,0) if not s else (4,0) if s=='ALL' else (3,GI[s[2:]]) if s.startswith('G:') else (2,IT[s[2:]]) if s.startswith('I:') else (1,EI[s])
    P('typedef struct { uint8_t k, id; const char *box, *todo, *clue; } hint_t;      // done when: 1 it has happened, 2 you have it, 3 the ghost is caught\nstatic const hint_t HINT[] = {%s};\n#define HINTS_N %d'%(','.join('{%d,%d,%s,%s,%s}'%(hk(a)+(esc(b),esc(c),esc(CLUE[a]) if a in CLUE else '0')) for a,b,c in HINTS),len(HINTS)))
    P('enum { '+', '.join('PX_%s = %d, PY_%s = %d'%(n,x,n,y) for n,(x,y) in PT.items())+' };      // spots the story needs')
    P('static const uint32_t NOGO[ROOMS_N][32] = {%s};      // floor you can see but never stand on'%','.join('[R_%s] = {%s}'%(k.upper(),','.join('[%d] = 0x%x'%(y,sum(1<<x for x,b in v if b==y)) for y in sorted({b for _,b in v}))) for k,v in NOGO.items()))
    P('typedef struct { uint8_t room; int8_t jewel, x, y; const char *words, *say; } secret_t;      // only the ghost eye can see these\nstatic const secret_t SECRET[] = {%s};\n#define SECRETS_N %d'%(','.join('{%d,%d,%d,%d,%s,%s}'%(RI[a],b,c_,d,esc(e),esc(f)) for a,b,c_,d,e,f in SEC),len(SEC)));P('static const char *const BIO[21][2] = {%s};'%','.join('{%s,%s}'%(esc(a),esc(b)) for a,b in BIO))
    P('typedef struct { uint16_t i; const char *say; } news_t; static const news_t NEWS[] = {%s};\n#define NEWS_N %d'%(','.join('{%d,%s}'%(i,esc(x)) for i,x in NI),len(NI)))
    print('plain things that talk:',sum(1 for t in T if t['text'] in KEEP_SAY),'silent:',sum(1 for t in T if not t['text'] and 'act' not in t and 'p' not in t and not t.get('flat')))
    F.close();import os;print('world.h',os.path.getsize('main/world.h'))
