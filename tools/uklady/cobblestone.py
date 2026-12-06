# Cobblestone: zamek. A na wale po prawej (wysoko, dojscie dluga rampa), B na dziedzincu po lewej, srodek bramami do holu CT.
from ukladlib import *
LAYOUT = U(name='Cobblestone', w=58, h=68,
  t=(14,58,30,64), j=(24,3,36,8), a=(40,6,53,18), b=(5,6,17,18), au=0, bu=0,
  dig=[(6,60,13,62),(5,29,9,62),(6,19,10,28),                          # zachodnia droga na B
       (24,36,30,57),(20,26,34,35),(26,19,29,25),(13,9,40,12),         # srodek, brama, hala CT
       (31,59,48,62),(44,19,49,58),(35,29,43,32),                      # wschodnia droga na A, laczenie ze srodka
       (11,29,19,32)],                                                 # srodek na B
  wall=[(22,31,23,32),(29,41,29,42),(46,40,47,41),(9,40,9,41),(44,12,45,13),(14,9,15,10),(20,60,21,61),(46,50,47,52),(31,31,32,32)],
  lv=[H((40,6,53,18),3), R((44,19,49,27),0,3,'-z'), R((37,9,39,12),0,3,'+x')],
  A=[((46,45),(46,18)), ((40,30),(45,18))], B=[((7,45),(8,20)), ((15,31),(9,19))], mid=(27,30))
