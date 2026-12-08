# Nuke 2.10 (wg opisu: wejscie z dworu - Outside - do Main i na A na gorze, na wprost Phoenix korytarzami w budynku na B; A i B sa w budynku,
# maja tylko wejscia). Nazwy miejscowek jak w CS: Outside, Main, Quad, Vent, Phoenix, Lobby, Secret, Rafters (korytarz nad A), Nest (gzyms nad A).
# A to POMOST 3 m nad B (jak w prawdziwej mapie). Quad (3 m) lezy tuz przy A: jedne drzwi (pojedyncze) z Quad na A; zaraz po prawej za nimi
# Vent z drabina w dol do tunelu, ktory wychodzi na korytarz przy B (po jednej stronie podwojne drzwi do Phoenixa, po drugiej pojedyncze drzwi
# na bombsite B). Z lewej strony Quad korytarze (3 m) prowadza do rampy w dol na korytarz przy B, a dalej, nad A, do drabiny na Nest:
# gzyms 6 m, z ktorego mozna zeskoczyc na A (3 m w dol = 25 HP). Tylko dwa poziomy (ziemia i pomost), wiec Nest to podniesiona podloga obok A.
# Wspolrzedne: siatka 2 m, x na wschod, z na poludnie. T startuja na poludniu (dwor wschodnio), CT na polnocy.
from ukladlib import *
LAYOUT = U(name='Nuke', w=50, h=62,
  t=(20,52,28,56), j=(21,2,29,4), a=(26,14,37,22), b=(28,14,37,22), au=1, bu=0,
  dig=flat(
    road([(29,54),(33,54)],3), room(34,38,46,54),                  # T -> Outside (dwor)
    room(18,38,19,44), room(20,43,33,44), room(18,24,19,37),       # Main: z dworu na zachod i pod gore (rampa, podest nad korytarzem, wejscie do Quad)
    room(28,39,33,40), room(21,34,27,40), room(24,28,25,33),       # z dworu do Lobby i Phoenix (prosto na polnoc do korytarza przy B)
    room(10,26,36,27), room(26,23,26,25),                          # korytarz przy B (Phoenix, rampa z lewej, tunel Vent)
    room(31,23,31,25), room(35,23,35,25),                          # pojedyncze drzwi na B (BS) z przedsionkami
    room(39,21,40,37), room(38,21,38,22),                          # Secret: z dworu prosto na polnoc do B od wschodu
    room(26,14,37,22),                                             # A (pomost) nad B
    room(14,14,23,23), room(24,19,25,19),                          # Quad i drzwi na A
    room(10,10,36,11), room(10,12,11,19), room(12,18,13,19), room(20,12,21,13), room(10,20,11,25),    # lewe korytarze (Rafters), rampa w dol, laczniki
    room(32,12,37,13),                                             # Nest: gzyms nad A
    room(24,5,25,9)),                                              # CT -> korytarze na Quad
  wall=[(38,43,41,46),(36,50,37,52),(42,48,43,49)],
  lv=[D((26,14,37,19),3), D((28,20,37,22),3), D((18,26,19,27),3),
      H((14,14,23,23),3), H((24,19,25,19),3), H((26,20,27,22),3),
      H((18,24,19,25),3), H((18,28,19,30),3), R((18,31,19,37),0,3,'-z'),
      H((10,10,36,11),3), H((10,12,11,19),3), H((12,18,13,19),3), H((20,12,21,13),3), R((10,20,11,25),0,3,'-z'),
      H((32,12,37,13),6), R((24,5,25,9),0,3,'+z')],
  ladders=[(26,23,'-z'), (33,11,'+z')],                            # Vent <-> tunel, korytarz (3 m) -> Nest (6 m)
  doors=[(24,19,24,19,'z','D'), (24,30,25,30,'x','D'), (31,23,31,23,'x','D'), (35,23,35,23,'x','D')],   # na A z Quad, podwojne do Phoenixa, dwa na BS
  A=[((19,35),(26,19,1)), ((26,25),(27,21))], B=[((25,32),(31,22)), ((39,34),(37,21))], mid=(24,43))
