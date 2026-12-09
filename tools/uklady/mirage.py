# Mirage (opisy: rampa ciemnych i palac do A, srodek z oknem, laczniki i dzungla do A, krotka/kladka do B, apartamenty do B;
# smoki: okno, laczniki, CT/stairs/dzungla na A, targ i van na B). Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Mirage', w=50, h=58,
  t=(18,50,27,54), j=(22,3,31,8), a=(5,12,14,20), b=(38,10,46,18), au=0, bu=0,
  dig=flat(
    road([(17,52),(9,52),(9,38),(12,38),(12,21)],3),          # rampa ciemnych
    road([(8,47),(3,47),(3,36),(6,36),(6,21)],2),             # palac
    road([(22,49),(22,34)],3), room(19,28,28,33),             # srodek i hala okna
    road([(19,30),(17,30),(17,16),(15,16)],2),                # lacznik do A (schody)
    road([(21,7),(18,7),(18,15)],2),                          # dzungla z CT
    road([(21,5),(10,5),(10,11)],2),                          # CT -> A
    road([(29,30),(33,30),(33,22),(39,22),(39,19)],2),        # krotka (short) do B
    road([(28,52),(42,52),(42,40),(46,40),(46,32),(43,32),(43,19)],2),   # apartamenty
    road([(32,6),(41,6),(41,9)],2),                           # CT -> B
    road([(24,9),(24,15),(27,15),(27,27)],2),                 # CT -> srodek
    room(8,27,10,28)),                                        # pomost nad scianka miedzy rampa a palacem (Ladder Room): drabiny z obu stron
  wall=[(6,14,7,15),(44,12,45,13)],
  lv=[R((17,24,18,26),0,1,'-z'), H((17,22,18,23),1), R((17,19,18,21),1,0,'-z'), H((8,27,10,28),3)],
  ladders=[(7,27,'+x'), (11,28,'-x')],
  A=[((9,44),(12,20)), ((17,28),(14,16))], B=[((46,36),(43,18)), ((33,26),(39,18))], mid=(22,42))
