# Inferno (opisy: wasko-kreta Banana do B, apartamenty zygzakiem do A, srodek, luk (arch) i biblioteka od CT, A long; smoki: Banana-CT,
# coffins, arch, biblioteka). Ciemni po lewej na dole. Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Inferno', w=50, h=58,
  t=(10,50,19,54), j=(24,3,33,8), a=(4,10,14,18), b=(35,9,45,17), au=0, bu=0,
  dig=flat(
    road([(20,52),(34,52),(34,46),(40,46),(40,40),(36,40),(36,32),(39,32),(39,18)],2),   # Banana
    road([(9,52),(4,52),(4,36),(8,36),(8,30),(5,30),(5,19)],2),                         # apartamenty
    road([(15,49),(15,38)],3), room(12,30,20,37),                                       # srodek (T rampa) i hala srodka
    road([(16,29),(16,16),(15,16)],2),                                                  # A long (arch)
    road([(21,33),(27,33),(27,24),(34,24),(34,18)],2),                                  # srodek -> B (bez slepego konca: laczy sie z sala bombsite'u)
    road([(23,7),(9,7),(9,9)],2),                                                       # CT -> A (biblioteka)
    road([(34,6),(40,6),(40,8)],2),                                                     # CT -> B
    road([(28,9),(28,14),(20,14),(20,28)],2)),                                          # CT -> srodek
  wall=[(43,12,44,13),(6,12,7,13)],
  lv=[R((8,32,9,34),0,1,'-z'), H((8,30,9,31),1), R((8,26,9,29),1,0,'-z')],
  doors=[(5,24,6,24,'x','D'), (15,7,15,8,'z','D')],                                    # drzwi apartamentow i biblioteki
  A=[((4,44),(5,18)), ((16,26),(14,16))], B=[((40,42),(39,17)), ((27,28),(35,17))], mid=(15,43))
LAYOUT = mirrorx(LAYOUT)     # w oryginale z perspektywy Ciemnych B jest po lewej, A po prawej
