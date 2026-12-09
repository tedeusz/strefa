# Nuke 2.12 - wg schematow CS2 (Nuke callouts): A i B leza jedno nad drugim w tej samej hali. Caly teren zewnetrzny (Outside, Main, Lobby, Quad,
# CT, T, korytarze Rafters) to plaskowyz 6 m nad podlogi hali B; hala A to pomost na 6 m nad B, wiec B ma sufit na 6 m (dwa razy wyzszy niz dawniej).
# Wejscia na A (poziom 6 m): Main od dworu, Vent (drabina z Tunnels), pojedyncze drzwi i trzy wejscia z Quad (kurnik) - wszystko w poludniowej scianie,
# od wschodu Heaven/CT, od zachodu Lobby (Hut). Gzyms Nest (9 m, 3 m nad A) przy zachodniej scianie: z niego mozna zeskoczyc na A (25 HP).
# Wejscia na B (poziom 0): od polnocy rampa (Bottom Ramp) z Rafters, od wschodu szyba do rozbicia (Window, 10 HP) i korytarz Secret/Outside ze schodami
# i drzwiami podwojnymi, od zachodu Decon (schody w dol i drzwi podwojne), od poludniowego zachodu pojedyncze drzwi z Tunnels (Vent).
# Siatka 2 m: x na wschod, z na poludnie. Dark (T) startuja na zachodzie, Light (CT) na wschodzie.
from ukladlib import *
HALL = (30, 18, 41, 29)
LAYOUT = U(name='Nuke', w=70, h=52,
  t=(3,23,8,28), j=(53,22,61,26), a=(31,19,40,28), b=(31,19,40,28), au=1, bu=0,
  dig=flat(
    room(9,25,22,26), room(12,27,13,35), room(11,29,13,30),                        # T: korytarz na wschod, w dol do Outside i do schodow Decon
    room(12,36,60,46),                                                             # Outside (dwor)
    room(23,24,28,27), room(28,23,28,23), room(29,26,29,27),                       # Lobby z Hut (wejscie do hali A od zachodu) i podstawa drabiny na Nest
    room(28,18,29,22),                                                             # Nest: gzyms 9 m przy hali A
    room(*HALL),                                                                   # hala A (pomost 6 m) nad halą B
    room(40,30,41,35),                                                             # Main: z Outside do hali A
    room(33,31,36,31), room(33,30,33,30), room(35,30,36,30),   # Quad (kurnik): wejscia z hali
    room(38,30,38,33), room(31,30,31,33), room(31,33,38,33),                       # Vent z drabina w dol i tunel do B (pojedyncze drzwi)
    room(35,6,36,17), room(31,2,40,5),                                             # rampa z gory do B (Bottom Ramp) i sala u jej szczytu
    room(24,3,30,4), room(24,5,25,23), room(41,3,61,4), room(60,5,61,21),         # korytarze Rafters nad Lobby i do CT
    room(42,19,47,19), room(48,19,57,19), room(58,19,58,21),                      # Window: szyba w przejsciu, w gore do CT
    room(42,23,47,26), room(48,24,52,25),                                          # wejscie od wschodu na A (Heaven) i dalej do CT
    room(42,28,55,29), room(56,27,57,29), room(56,30,57,35),                       # Secret: korytarz od B (drzwi podwojne, schody w gore), do CT i na Outside
    room(14,29,29,30)),                                                            # Decon: schody w gore do T, drzwi podwojne
  wall=[(37,22,38,23), (18,38,21,41), (26,40,28,42), (50,38,51,43), (30,40,33,41)],
  lv=[H((1,1,68,50),6), H(HALL,0), H((28,18,29,22),9), D(HALL,6),
      R((35,6,36,17),6,0,'+z'),
      R((48,19,57,19),0,6,'+x'), R((44,28,55,29),0,6,'+x'), R((14,29,25,30),0,6,'-x'),
      H((42,19,47,19),0), H((42,28,43,29),0), H((26,29,29,30),0),
      H((38,31,38,33),0), H((31,30,31,33),0), H((31,33,38,33),0)],
  ladders=[(38,31,'-z'), (28,23,'-z')],                          # Vent <-> tunel, Lobby -> Nest
  doors=[(36,30,36,30,'x','D'), (31,30,31,30,'x','D'), (35,33,35,33,'z','D'), (27,29,27,30,'z','D'), (43,28,43,29,'z','D')],
  windows=[(43,19)],                                              # szyba do rozbicia (10 HP) w przejsciu na wschod od B
  A=[((40,34),(40,29,1)), ((45,24),(41,24,1))], B=[((27,29),(31,28)), ((46,19),(40,20))], mid=(41,40))
