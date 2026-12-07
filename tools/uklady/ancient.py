# Ancient (opisy: A main (dluga hala ze schodami), "elbow" na starcie srodka, srodek z pudelkiem, donut (kolisty pierscien wokol filaru) do A, jaskinia (cave)
# i dluga rampa do B z filarem na bombsite; smoki: elbow, donut, cave, rampa B). Wlasne wspolrzedne, siatka 2 m.
from ukladlib import *
LAYOUT = U(name='Ancient', w=50, h=62,
  t=(20,52,29,56), j=(21,3,30,8), a=(4,10,14,19), b=(36,10,45,19), au=0, bu=0,
  dig=flat(
    road([(19,54),(8,54),(8,40),(11,40),(11,21)],3),             # A main
    road([(24,51),(24,44),(28,44),(28,36)],2), room(24,26,34,35),   # elbow i srodek
    room(15,22,21,28), road([(22,25),(23,25)],2),                # donut
    road([(15,22),(15,19),(14,19)],2),                           # donut -> A
    road([(30,54),(44,54),(44,38),(42,38),(42,20)],3),           # rampa B
    road([(35,28),(36,28),(36,20)],2),                           # cave -> B
    road([(20,6),(9,6),(9,9)],2),                                # CT -> A
    road([(31,6),(41,6),(41,9)],2),                              # CT -> B
    road([(26,9),(26,14),(30,14),(30,25)],2)),                   # CT -> srodek
  wall=[(17,24,19,26),(5,12,6,13),(43,12,44,13)],
  lv=[R((10,35,12,37),0,1,'-z'), H((10,33,12,34),1), R((10,30,12,32),1,0,'-z'),
      R((43,45,45,47),0,1,'-z'), H((43,43,45,44),1), R((43,40,45,42),1,0,'-z')],
  doors=[(36,24,37,24,'x','G')],                                                      # uchylone drzwi B (jaskinia -> B)
  A=[((8,46),(11,19)), ((26,32),(14,19))], B=[((44,50),(42,19)), ((33,30),(36,19))], mid=(24,46))
