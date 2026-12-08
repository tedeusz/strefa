# Nuke (opisy: lobby z waskimi drzwiami Hut i Squeaky do A, duzy plac Outside z silosem i kontenerem, Main do A, dlugi korytarz Radio/Trophy/Ramp
# do B, Secret/tunele do B; smoki: Squeaky, Hut, Main, Ramp-Trophy, Secret). Wlasne wspolrzedne, siatka 2 m.
# Pietra: A jest PIETRO NAD B (jak w prawdziwej mapie). Na A (3 m) wchodzi sie rampami z Hut i Squeaky oraz od strony CT; do B (pod nia)
# schodzi sie Radio/Trophy od poludnia, Main od wschodu i Secret.
from ukladlib import *
LAYOUT = U(name='Nuke', w=50, h=62,
  t=(20,52,28,56), j=(21,3,29,8), a=(5,18,16,26), b=(5,18,16,26), au=1, bu=0,
  dig=flat(
    road([(24,51),(24,41)],3), room(21,34,27,40),                  # lobby
    road([(20,38),(8,38),(8,27)],2),                               # drzwi Hut -> A (rampa w gore)
    road([(20,36),(14,36),(14,27)],2),                             # drzwi Squeaky -> A (rampa w gore)
    room(34,40,46,54), road([(29,54),(33,54)],3),                  # plac Outside
    road([(34,39),(30,39),(30,22),(17,22)],2),                     # Main do B (z boku, na dole)
    road([(27,30),(32,30),(32,32),(12,32),(12,27)],2), road([(24,33),(24,30),(27,30)],2),   # Radio, Trophy, Ramp do B
    road([(45,39),(45,13),(36,13),(36,11),(19,11),(19,22)],2),     # Secret i tunele do B
    room(5,18,16,26),                                              # A nad B
    road([(20,6),(10,6),(10,17)],2),                               # CT -> A (rampa w gore)
    road([(23,9),(23,16),(26,16),(26,32)],2),                      # CT -> lobby
    room(10,27,11,28)),                                            # polka nad B: drabina z korytarza (Vent/Heaven) i zejscie na A
  wall=[(38,43,41,46),(36,50,37,52),(42,48,43,49),(9,20,10,21)],
  lv=[D((5,18,16,26),3), R((8,27,9,36),0,3,'-z'), R((14,27,15,36),0,3,'-z'), R((10,8,11,17),0,3,'+z'), H((10,27,11,28),3)],
  ladders=[(12,28,'-x')],
  doors=[(19,36,19,37,'z','D'), (19,38,19,39,'z','D'), (18,22,18,23,'z','D')],      # Squeaky i Hut (do A, razem zamykaja caly przesmyk) oraz podwojne drzwi do B
  A=[((8,37,0),(8,24,1)), ((10,9,0),(10,22,1))], B=[((12,31),(12,24)), ((19,14),(17,22))], mid=(24,44))
