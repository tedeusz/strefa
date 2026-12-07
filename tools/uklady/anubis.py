# Anubis (opisy: kanal (Water/Canal) pod srodkiem, wasky most (Bridge) nad nim, Mid Doors, laczniki (Connector) do obu bombsite'ow, A main z Heaven,
# B main (Outside Long) z Palace; smoki: most, laczniki, B main). Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Anubis', w=50, h=62,
  t=(20,52,29,56), j=(22,3,31,8), a=(4,10,13,19), b=(36,9,45,19), au=0, bu=0,
  dig=flat(
    road([(19,54),(9,54),(9,44)],3), road([(9,44),(13,44),(13,32),(8,32),(8,20)],2),   # A main (ulica)
    road([(30,54),(41,54),(41,46)],3), road([(41,46),(45,46),(45,34),(40,34),(40,20)],2),   # B main (Outside Long)
    road([(24,51),(24,40)],3), road([(24,39),(24,31)],2), room(19,24,30,30),            # srodek, most i hala
    road([(14,38),(18,38),(18,41),(30,41),(30,38),(45,38)],2),                          # kanal (woda)
    road([(18,27),(16,27),(16,16),(14,16)],2),                                          # lacznik do A
    road([(31,27),(34,27),(34,22),(37,22),(37,20)],2),                                  # lacznik do B
    road([(21,6),(9,6),(9,9)],2),                                                       # CT -> A
    road([(32,6),(40,6),(40,8)],2),                                                     # CT -> B
    road([(26,9),(26,16),(28,16),(28,23)],2)),                                          # CT -> srodek
  wall=[(6,12,7,13),(43,11,44,12)],
  lv=[],
  doors=[(24,35,25,35,'x','G'), (43,34,43,35,'z','G')],                               # uchylone bramy: Mid Doors i brama B
  A=[((9,50),(9,19)), ((16,24),(14,16))], B=[((41,50),(40,19)), ((34,24),(37,19))], mid=(24,47))
LAYOUT = mirrorx(LAYOUT)     # w oryginale z perspektywy Ciemnych B jest po lewej, A po prawej
