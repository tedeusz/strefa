# Ancient: swiatynia. B po lewej: dlugie wejscie skrajem i krotkie przez tunel i wode; srodek to "obwarzanek" wokol bloku;
# A po prawej na stopniach, dojscie glownym korytarzem i jaskinia.
from ukladlib import *
LAYOUT = U(name='Ancient', w=58, h=66,
  t=(18,56,36,62), j=(24,3,36,8), a=(38,8,52,22), b=(5,8,19,22), au=0, bu=0,
  dig=[(6,56,17,59),(6,22,10,55),(14,46,17,55),(12,34,22,43),(14,22,17,33),      # B: dlugie, tunel, woda, krotkie
       (26,38,32,55),(22,24,36,37),(26,13,32,23),(13,9,37,12),                     # srodek, obwarzanek, CT
       (37,56,50,59),(44,23,50,55),(37,30,43,33),(40,23,43,29)],                   # A: glowne i jaskinia
  wall=[(26,28,31,33),(28,48,29,49),(8,40,8,41),(46,40,47,41),(27,16,28,17),(24,41,25,42),(40,50,41,51),(14,12,15,13),(46,12,47,13),(30,44,31,45)],
  lv=[H((38,8,52,22),2), R((37,9,39,12),0,2,'+x'), R((44,23,50,29),0,2,'-z'), R((40,23,43,29),0,2,'-z')],
  A=[((47,45),(47,22)), ((41,31),(41,22))], B=[((8,45),(8,22)), ((15,38),(15,22))], mid=(29,40))
