# Serwer gry sieciowej Strefa (od 1.14)

Etap 1: **deathmatch drużynowy** Ciemni kontra Jaśni, do 10 graczy na stronę, 20 w pokoju. Serwer sam liczy trafienia, obrażenia, zgony i odrodzenia. Boty w sieci jeszcze nie grają (to kolejny etap), puste miejsca zostają puste.

W repozytorium nie ma żadnej domeny, adresu IP ani kodów. Wszystko to ustawiasz tylko u siebie.

## Jak to działa

```
gracz (Strefa.exe)  --wss, port 443-->  Apache (twój certyfikat TLS)
                                          |  ProxyPass /strefa
                                          v
                                   ws://127.0.0.1:7777  (strefa-serwer)
```

- Serwer nasłuchuje wyłącznie na `127.0.0.1`. Z internetu widać tylko Apache, i to jedną ścieżkę.
- Szyfrowanie (wss) kończy Apache twoim certyfikatem. Serwer gry mówi zwykłym WebSocketem, ale tylko z Apache na tej samej maszynie.
- Adres gracza serwer bierze z ostatniego wpisu nagłówka `X-Forwarded-For` (dopisuje go Apache). Służy do limitu połączeń (4 z jednego adresu) i blokad.

## Dwa rodzaje kodów

- **Kod hosta** – zezwala na *utworzenie* gry. Masz go tylko ty (lub osoby, którym zaufasz). Leży w pliku na serwerze, jeden kod w wierszu.
- **Kod zaproszenia** – losowy, tworzony przy każdej grze, pokazywany gospodarzowi w poczekalni. Zezwala tylko na *dołączenie* do tej jednej gry. Znajomym przekazujesz adres serwera i ten kod.

Utworzenie kodu hosta:

```
./strefa-serwer --gen > kody-hosta.txt
chmod 600 kody-hosta.txt
```

## Budowa i uruchomienie

```
gcc -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIE -pie \
    -Wl,-z,relro,-z,now serwer/serwer.c -o strefa-serwer -lm
./strefa-serwer --port 7777 --kody /etc/strefa/kody-hosta.txt
```

Opcje: `--port N` (domyślnie 7777), `--bind ADRES` (domyślnie 127.0.0.1; inny adres tylko do prób w sieci domowej, bez szyfrowania), `--kody PLIK`, `--sciezka /` (ścieżka, pod którą serwer przyjmuje połączenie), `--gen`.

Testy serwera (40 sprawdzeń: uzgadnianie WebSocket, kody, pokoje, walidacja ruchu, trafienia, limity, blokady):

```
python3 serwer/testy/test_serwer.py ./strefa-serwer
```

## Apache (przykład, wartości w nawiasach ustaw u siebie)

```
a2enmod proxy proxy_http proxy_wstunnel ssl headers

<VirtualHost *:443>
    ServerName <TWOJA-DOMENA>
    SSLEngine on
    SSLCertificateFile    <ŚCIEŻKA-DO-CERTYFIKATU>
    SSLCertificateKeyFile <ŚCIEŻKA-DO-KLUCZA>

    # tylko ta jedna ścieżka idzie do gry
    ProxyPass        "/strefa" "ws://127.0.0.1:7777/" upgrade=websocket
    ProxyPassReverse "/strefa" "ws://127.0.0.1:7777/"
    ProxyTimeout 120
</VirtualHost>
```

W grze wpisujesz adres `<TWOJA-DOMENA>/strefa` (bez `wss://`, gra sama używa szyfrowania). Do prób bez TLS: `ws://adres:port`.

## Izolacja od Home Assistanta

Serwer nie powinien mieć żadnego dostępu do reszty domu. Najprostsze, w kolejności od najmocniejszej:

1. **Kontener** (Docker/Podman) bez sieci hosta, z opublikowanym portem tylko na `127.0.0.1`:
   `docker run --rm --read-only --cap-drop ALL --security-opt no-new-privileges --user 65534 -p 127.0.0.1:7777:7777 ...`
2. **systemd z piaskownicą** (jednostka niżej).
3. Osobne konto bez uprawnień administratora, bez dostępu do katalogów Home Assistanta.

Przykładowa jednostka `/etc/systemd/system/strefa-serwer.service`:

```
[Unit]
Description=Serwer gry Strefa
After=network.target

[Service]
ExecStart=/opt/strefa/strefa-serwer --port 7777 --kody /etc/strefa/kody-hosta.txt
DynamicUser=yes
NoNewPrivileges=yes
ProtectSystem=strict
ProtectHome=yes
PrivateTmp=yes
PrivateDevices=yes
ProtectKernelTunables=yes
ProtectKernelModules=yes
ProtectControlGroups=yes
RestrictAddressFamilies=AF_INET
RestrictNamespaces=yes
SystemCallFilter=@system-service
CapabilityBoundingSet=
MemoryMax=256M
TasksMax=64
Restart=on-failure
LoadCredential=kody:/etc/strefa/kody-hosta.txt

[Install]
WantedBy=multi-user.target
```

(Jeśli użyjesz `LoadCredential`, wskaż plik jako `--kody ${CREDENTIALS_DIRECTORY}/kody`; w prostszej wersji daj plikowi prawa odczytu dla użytkownika usługi.)

Zapora: z zewnątrz otwarty tylko port 443 (Apache). Portu 7777 nie przekierowuj na routerze.

## Etapy wdrożenia

1. **Ty sam** na jednym komputerze (`127.0.0.1`), dwa okna gry.
2. **Sieć domowa** (`--bind` na adres LAN, bez szyfrowania, tylko próba).
3. **Internet** przez Apache i wss, najpierw z jedną zaufaną osobą, z włączonym logowaniem.

Przed etapem 3 zrób: skan portów z zewnątrz (ma być widoczny tylko 443), próbę połączenia bez kodu, ze złym kodem, kilkoma połączeniami naraz i z wysyłaniem śmieci, oraz sprawdź, że z konta/kontenera serwera nie da się dosięgnąć Home Assistanta.

## Zabezpieczenia w serwerze

- własna obsługa RFC 6455, limity rozmiaru ramek i wiadomości, maski wymagane od klienta;
- kod hosta lub zaproszenia przy wejściu, po kilku błędach blokada adresu na czas;
- limit połączeń na adres, limit pokoi i graczy, wyrzucanie bezczynnych;
- ruch **nie jest symulowany przez klienta na ślepo**: serwer sprawdza każdą pozycję tym samym kodem kolizji co gra (`kolizje.h`), z budżetem prędkości; przy oszustwie cofa gracza (numer epoki);
- trafienia liczy serwer, z kompensacją opóźnienia (historia pozycji), ogień przyjazny włączony (zabicie swojego to −1 fragment);
- pocisk, obrażenia, amunicja, przeładowanie i zakupy po stronie serwera, klient tylko prosi.

## Protokół (tekstowy, jedna wiadomość WebSocket = jedna linia)

Klient → serwer: `HI proto nazwa postać strona`, `NEW kodhosta mapa tryb`, `JOIN kod`, `S` (pozycja, 20 razy na sekundę), `F` (strzał), `K` (nóż), `G`, `L` (przeładowanie), `PICK`, `MAP`, `GO`, `SIDE`, `PING`, `LEAVE`, `BYE`.
Serwer → klient: stan poczekalni i graczy, pozycje innych, `LD` (uzbrojenie), trafienia, zabójstwa, odrodzenia, tabela.
Dokładny format znajdziesz w `serwer/serwer.c` (funkcje `onLine`, `cmdNew`, `cmdJoin`) i `siec.h` (`netHandle`).

## Ograniczenia etapu 1

- tylko deathmatch drużynowy, bez bomby i rund;
- boty nie wypełniają pustych miejsc (planowane);
- Android bez trybu sieciowego;
- trafienia sprawdzane względem pełnych brył postaci, bez osobnych stref głowy w sieci.
