# Dom 2.13 - dom jednorodzinny z ogrodem (wg katalogowego projektu: rzuty parteru i poddasza, elewacje) w skali ok. 2,5 razy wiekszej.
# Zadnych danych osobowych: ukladu nie da sie rozpoznac, to typowy dom z katalogu. Siatka 2 m: x na wschod, z na poludnie.
# Ulica na poludniu (start Ciemnych), przed domem trawnik z furtka i brama wjazdowa, po prawej stronie garaz (brama sekcyjna),
# po lewej drzwi wejsciowe. Dalej na polnoc dom (salon z kuchnia z tarasowymi drzwiami na ogrod, klatka schodowa, lazienka),
# podjazd po wschodniej stronie i waski pas trawnika po zachodniej, na samej polnocy ogrod: domek na palach, basen, pergola, trawy ozdobne.
# Jasni startuja na tylach ogrodu (palety z kostka przy tylnej bramie). A = salon z kuchnia, B = koniec podjazdu z samochodem.
# Styl glamour: marmurowe podlogi i sciany (tez w lazience), zlote akcenty.
# Poddasze: nad klatka i garazem (pomost 3 m), na tylach plaskowyz 3 m nad kotlownia; do poddasza prowadza schody (rampa 3 m).
# Z balkonowych drzwi sypialni mozna zeskoczyc na ogrod (3 m = 25 HP). Szyby do rozbicia (10 HP): naroznik salonu od zachodu i okno klatki.
from ukladlib import *
UP = (12, 26, 17, 30)          # poddasze na tylach: korytarz i sypialnia nad kotlownia (plaskowyz 3 m)
LAYOUT = U(name='Dom', w=26, h=60,
  t=(7,56,18,57), j=(9,5,16,8), a=(5,27,9,32), b=(19,26,24,31), au=0, bu=0,
  dig=flat(
    room(1,51,24,58),                                   # ulica
    room(4,50,4,50), room(19,50,22,50),                 # furtka i brama wjazdowa
    room(1,41,13,49), room(14,45,24,49),                # trawnik przed domem
    room(19,25,24,44),                                  # podjazd wzdluz garazu
    room(1,25,2,40),                                    # pas trawnika po zachodniej stronie
    room(1,1,24,24),                                    # ogrod
    room(4,26,10,32), room(4,33,10,36),                 # salon i kuchnia (otwarta przestrzen)
    room(4,37,7,39), room(5,40,5,40),                   # przedpokoj i drzwi wejsciowe
    room(8,38,8,38), room(9,37,10,39),                  # lazienka (marmur) z drzwiami z przedpokoju
    room(6,25,7,25),                                    # drzwi tarasowe salonu
    room(11,36,11,38),                                  # przejscie z klatki do kuchni
    room(12,36,17,39), room(14,31,17,35),               # klatka schodowa
    room(12,31,13,35),                                  # schody (rampa na poddasze)
    room(14,40,17,43), room(15,44,16,44),               # garaz i brama garazowa
    room(18,37,18,37),                                  # drzwi boczne na podjazd
    room(*UP), room(15,25,16,25),                       # poddasze i drzwi balkonowe nad ogrodem
    room(3,27,3,27), room(18,33,18,33),                 # szyby
    room(20,3,21,4), room(20,5,20,5)),                  # domek na palach i drabina
  wall=[(14,26,14,28),                                  # sciana sypialni
        (4,9,5,10),                                     # basen
        (20,18,20,18), (23,18,23,18),                   # filary pergoli
        (3,12,4,13), (21,10,22,11), (2,3,3,4), (23,8,24,9),                    # trawy ozdobne i swierki
        (6,4,7,5), (18,4,18,5),                                                # palety z kostka brukowa przy tylnej bramie
        (22,27,24,29), (21,37,22,38), (23,42,24,43), (19,32,20,33), (22,20,23,21), (15,46,16,47), (8,44,9,45), (2,45,3,46), (21,44,22,45)],   # samochod na koncu podjazdu, auto, krzewy
  lv=[H(UP,3), D((14,31,17,39),3), R((12,31,13,35),0,3,'-z'), H((20,3,21,4),1.25), H((15,25,16,25),3)],
  ladders=[(20,5,'-z')],
  doors=[(5,40,5,40,'x','D'), (8,38,8,38,'z','D'), (6,25,7,25,'x','D'), (18,37,18,37,'z','D'), (15,44,16,44,'x','G'),
         (4,50,4,50,'x','D'), (19,50,20,50,'x','G'), (21,50,22,50,'x','G')],
  windows=[(3,27), (18,33)],
  A=[((5,39),(7,33)), ((15,38),(11,37))], B=[((21,40),(21,31)), ((17,22),(20,26))], mid=(12,38))
