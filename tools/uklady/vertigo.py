# Vertigo (opisy: dwa pietra; ciemni startuja nisko i wchodza na gore trzema wejsciami: dluga rampa A, schody srodka, schody B; B przy CT, laczniki, winda;
# jedyne dlugie linie: rampa A i srodek). Gora = +3 m, rampy po 9 pol. Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Vertigo', w=50, h=62,
  t=(20,52,29,56), j=(20,3,29,8), a=(4,14,13,24), b=(35,9,44,17), au=0, bu=0,
  dig=flat(
    road([(19,54),(6,54),(6,48),(9,48),(9,25)],3),               # rampa A (dolna czesc i gorna)
    road([(23,51),(23,30)],3), room(19,24,28,31),   # srodek i hala
    road([(30,54),(44,54),(44,48),(37,48),(37,32),(41,32),(41,18)],3),         # schody B
    road([(18,27),(15,27),(15,20),(14,20)],2),                   # winda do A
    road([(29,27),(33,27),(33,16),(35,16)],2),                   # laczniki do B
    road([(19,6),(9,6),(9,13)],2),                               # CT -> A
    road([(30,6),(40,6),(40,8)],2),                              # CT -> B
    road([(24,9),(24,14),(27,14),(27,23)],2),                    # CT -> srodek
    room(3,50,4,51), room(2,18,3,19)),                           # dolna polka (winda) i gorna polka nad A (Top Ladder)
  wall=[(6,16,7,17),(40,12,41,13),(11,50,12,51)],
  lv=[H((1,1,48,36),3), R((8,37,10,45),0,3,'-z'), R((22,37,24,45),0,3,'-z'), R((36,37,38,45),0,3,'-z'), H((3,50,4,51),3), H((2,18,3,19),6)],
  ladders=[(5,50,'-x'), (4,18,'-x')],
  A=[((9,47),(9,24)), ((23,48),(14,20))], B=[((40,48),(41,17)), ((33,22),(35,16))], mid=(23,42))
