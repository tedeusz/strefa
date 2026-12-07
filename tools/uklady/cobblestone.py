# Cobblestone (opisy: dlugi A z drzwiami, podziemie (underpass) i pokoj Drop do B, B long z zadaszonym tunelem i Broken Wall, polaczenie srodka;
# smoki: drzwi dlugiej A, Drop, B long). Zamek: waskie bramy. Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Cobblestone', w=50, h=62,
  t=(19,52,28,56), j=(22,3,31,8), a=(5,12,14,20), b=(36,10,46,18), au=0, bu=0,
  dig=flat(
    road([(18,54),(8,54),(8,46),(12,46),(12,22)],3),               # dluga A ze zdaszona brama
    road([(24,51),(24,38)],3), room(20,30,30,37),                  # srodek (dziedziniec)
    road([(19,33),(17,33),(17,16),(15,16)],2),                     # underpass do A
    road([(31,33),(38,33),(38,19)],2),                             # Drop do B
    road([(29,54),(44,54),(44,42)],3), road([(44,41),(44,34)],2), road([(44,33),(44,19)],3),   # B long z tunelem
    road([(21,6),(10,6),(10,11)],2),                               # CT -> A
    road([(32,6),(40,6),(40,9)],2),                                # CT -> B
    road([(27,9),(27,13),(30,13),(30,29)],2)),                     # CT -> dziedziniec
  wall=[(13,33,13,36),(8,14,9,15),(44,12,45,13)],
  lv=[R((44,24,45,26),0,1,'-z'), H((44,22,45,23),1), R((44,19,45,21),1,0,'-z')],
  A=[((12,44),(12,20)), ((17,28),(14,16))], B=[((44,38),(44,18)), ((34,33),(38,18))], mid=(24,44))
LAYOUT = mirrorx(LAYOUT)     # w oryginale z perspektywy Ciemnych B jest po lewej, A po prawej
