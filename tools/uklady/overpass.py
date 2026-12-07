# Overpass (opisy: park z fontanna, dlugie A (long) obok, krotkie A przez toalety, hub srodka, lacznik (connector) z drzwiami Squeaky do wody (Water),
# tunel Monster z T do B, krotkie tunele i B short; bombsite B to kanal. Smoki: Bridge, Heaven, toalety). Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Overpass', w=50, h=64,
  t=(20,54,29,58), j=(22,3,31,8), a=(4,10,14,19), b=(36,10,46,18), au=0, bu=0,
  dig=flat(
    road([(19,56),(5,56),(5,45)],3), room(4,38,12,44),           # park: fontanna
    road([(8,37),(8,20)],3),                                     # long A
    road([(13,43),(18,43)],2),                                   # fontanna -> hub
    road([(18,41),(17,41),(17,32),(13,32),(13,20)],2),           # krotkie A przez toalety
    road([(22,53),(22,44)],3), room(19,36,29,43),                # hub srodka
    road([(22,35),(22,26),(32,26)],2), room(33,24,41,30),        # connector do wody
    road([(30,40),(36,40),(36,31)],2),                           # krotki tunel
    road([(30,57),(44,57),(44,48),(47,48),(47,36),(45,36),(45,19)],2),   # Monster
    road([(38,23),(38,19)],2),                                   # B short
    road([(21,6),(9,6),(9,9)],2),                                # CT -> A
    road([(32,6),(40,6),(40,9)],2),                              # CT -> B
    road([(27,9),(27,25)],2),                                    # CT -> connector
    room(47,27,48,28), room(1,40,3,41)),                         # polki nad tunelami i fontanna: drabiny (Upper/Lower tunnels)
  wall=[(6,12,7,13),(44,12,45,13)],
  lv=[R((13,26,14,28),0,1,'-z'), H((13,24,14,25),1), R((13,21,14,23),1,0,'-z'), H((47,27,48,28),3), H((1,40,3,41),3)],
  ladders=[(46,27,'+x'), (4,40,'-x')],
  doors=[(28,26,28,27,'z','D')],                               # drzwi lacznika (Squeaky) do wody
  A=[((5,50),(8,19)), ((17,36),(13,19))], B=[((47,42),(45,18)), ((36,35),(38,18))], mid=(22,48))
