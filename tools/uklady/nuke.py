# Nuke: dwa pietra jedna nad druga. Podworko Ciemnych stoi na tej samej wysokosci co A (pomost), B jest pod A i prowadza do niego
# dwie dlugie rampy w dol (rampa i tajne przejscie) oraz schody z hali CT.
from ukladlib import *
LAYOUT = U(name='Nuke', w=60, h=70,
  t=(40,60,56,66), j=(8,3,20,8), a=(9,13,22,25), b=(8,14,21,26), au=1, bu=0,
  dig=[(6,3,34,11),(2,9,5,11),                                          # hala CT i schody w dol
       (6,12,23,27),(2,12,4,27),(5,19,5,23),                                      # A na pomoscie nad B; zachodnie wejscie na B
       (24,12,34,30),(35,12,37,14),(35,28,37,30),                       # glowny hol, drzwi chatki i lobby
       (38,10,57,66),                                                   # podworko
       (7,28,10,49),(11,38,37,41),(11,46,37,49)],                       # kolumna do B, rampa, tajne przejscie
  wall=[(46,44,50,48),(42,28,44,30),(52,20,54,24),(28,20,29,21),(27,14,27,15),(13,17,14,18),(17,21,18,22),(44,54,46,55),(40,18,41,19)],
  lv=[H((6,3,34,11),3), H((2,9,5,11),3), D((6,12,23,27),3), H((24,12,34,30),3), H((35,12,37,14),3), H((35,28,37,30),3), H((38,10,57,66),3),
      R((2,12,4,17),3,0,"+z"),
      R((32,38,37,41),0,3,'+x'), R((32,46,37,49),0,3,'+x')],
  A=[((30,13,0),(22,15,1)), ((36,29,0),(22,24,1))], B=[((20,39),(9,26)), ((20,47),(8,26))], mid=(45,36))
