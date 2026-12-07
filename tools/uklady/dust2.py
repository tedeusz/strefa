# Dust II (opis z callout-ow: Long A z drzwiami, srodek z drzwiami i skrzynka xbox, Catwalk/Short, tunele B, B doors; smoki: drzwi dlugiej,
# xbox/mid doors, CT, tunele). Wspolrzedne wlasne, siatka 2 m. Ciemni na dole, A po lewej, B po prawej.
from ukladlib import *
LAYOUT = U(name='Dust II', w=50, h=60,
  t=(18,52,25,56), j=(28,3,36,8), a=(6,11,16,19), b=(38,10,46,18), au=0, bu=0,
  dig=flat(
    road([(17,53),(6,53),(6,41)],3),            # wyjscie z dlugiej: zewnetrzna dluga
    road([(6,41),(6,40)],2), road([(6,40),(10,40)],2),   # drzwi dlugiej (waskie, smok je zamyka)
    road([(10,39),(10,22)],4),                  # Long A: prosta ~40 m (AWP)
    room(4,26,7,31), road([(7,29),(8,29)],2),   # dolek (pit)
    road([(22,51),(22,31)],3),                  # srodek: prosta od spawnu do drzwi
    road([(22,30),(22,29)],2),                  # mid doors
    room(19,21,25,28),                          # CT mid
    road([(21,34),(15,34),(15,20)],2),          # catwalk i short do A (schody)
    road([(19,24),(15,24)],2),                  # CT mid -> short
    road([(19,20),(19,15),(29,15),(29,9)],2),   # CT mid -> spawn jasnych
    road([(26,55),(34,55),(34,50),(42,50),(42,40)],2),          # gorne tunele
    road([(42,40),(38,40),(38,28),(45,28),(45,19)],2),   # dolne tunele i wyjscie na B
    road([(38,36),(24,36)],2),                  # laczenie dolnych tuneli ze srodkiem
    road([(26,27),(31,27),(31,22),(40,22),(40,19)],2),          # B doors z CT mid
    road([(28,8),(19,8),(19,12),(17,12)],2),    # CT -> A
    road([(37,4),(42,4),(42,10)],2)),            # CT -> B
  wall=[(12,30,12,32),(43,13,44,14),(7,13,8,14)],
  lv=[H((6,11,16,19),1), R((9,20,12,22),0,1,'-z'), R((15,20,16,22),0,1,'-z'), R((17,12,19,13),0,1,'-x')],
  doors=[(8,40,8,41,'z','G'), (22,29,23,29,'x','G'), (35,22,35,23,'z','G')],      # uchylone bramy: Long Doors, Mid Doors, B Doors
  A=[((6,46),(10,19)), ((15,30),(16,19))], B=[((42,46),(45,19)), ((31,24),(40,19))], mid=(22,44))
LAYOUT = mirrorx(LAYOUT)     # w oryginale z perspektywy Ciemnych B jest po lewej, A po prawej
