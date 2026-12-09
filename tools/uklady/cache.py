# Cache (opisy: trzy tory: A main z drzwiami Squeaky, srodek z garazem i autostrada (highway) do A, B halls z checkers i przewodami; smoki: mid/vents,
# A main, checkers). Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Cache', w=50, h=62,
  t=(20,52,29,56), j=(23,3,32,8), a=(4,13,13,21), b=(36,10,45,18), au=0, bu=0,
  dig=flat(
    road([(19,53),(7,53),(7,42),(11,42),(11,34),(8,34),(8,22)],2),      # A main
    road([(24,51),(24,36)],3), room(19,30,29,35),                       # garaz i srodek
    road([(18,32),(15,32),(15,18),(14,18)],2),                          # highway do A
    road([(30,32),(34,32)],2), room(33,22,39,29), road([(36,21),(36,19)],2),   # vents i checkers do B
    road([(30,53),(46,53),(46,40),(41,40),(41,32),(44,32),(44,19)],2),  # B halls i B main
    road([(22,7),(10,7),(10,12)],2),                                    # CT -> A
    road([(33,6),(40,6),(40,9)],2),                                     # CT -> B
    road([(25,9),(25,14),(22,14),(22,29)],2)),                          # CT -> srodek
  wall=[(6,15,7,16),(42,12,43,13),(36,25,37,26)],
  lv=[R((44,27,45,29),0,1,'-z'), H((44,24,45,26),1), R((44,21,45,23),1,0,'-z')],
  A=[((8,50),(8,21)), ((16,28),(14,18))], B=[((46,44),(44,18)), ((31,32),(36,19))], mid=(24,42))
LAYOUT = mirrorx(LAYOUT)     # w oryginale z perspektywy Ciemnych B jest po lewej, A po prawej
