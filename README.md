# Nastavení konzole:
-	Pro rovnoměrný pohyb hada vertikálně a horizontálně může uživatel změnit typ jeho konzole na takovou, kde má každý znak stejnou výšku a stejnou šířku

-	Pro správnou funkci hry je třeba aby veškeré znaky byly viditelné na konzoli

-	Pomocí parametrů WIDTH a HEIGHT v funkce.h může uživatel nastavit velikost jeho hracího pole
# funkce.h
-	Definovaná šířka a délka hracího pole


-	Směr je reprezentován jako int, ale pro vlastní potřebu si směry definuji jako UP, DOWN,LEFT a RIGHT

-	Definice základní hodnoty rychlosti a inkrementu, o kolik se zvýší na každém novém levelu

-	Definice proměnných které používám ve funkci main

-	Hlavičky funkcí
# funkce.c
-	Používám základní knihovny stdio.h a stlib.h a také time.h pro funkci srand(time(NULL)) a conio.h např. pro funkci _kbhit() a moji funkce.h
-	Dále definuju všechny potřebné proměnné
## Funkce Setup()
-	Nastavení náhodného generátoru

-	Gameover = 0  hra může běžet, základní skóre je nula, výchozí směr je doprava, hlava začíná uprostřed hracího pole, ovoci se vybírá náhodná pozice, délka ocasu je 0 a základní level je 1
-	Vytvoření překážek, jejichž počet koreluje s velikostí pole, náhodné rozestavení po poli
## Funkce Draw()
-	Vyčistí celou konzoli, pak vypíše nejdříve ascii art, poté horní okraj pole, potom v rámci forloopu velkého jako jsou dimenze pole kreslí po řádcích levý a pravý okraj a mezitím se v každé části ptá jestli se na dané pozici nenachází hlava/ ocas/ překážka nebo ovoce, pokud nic nenajde napíše jen mezeru. Na konci vypíše spodní okraj.

-	Pod ním se nachází tabulka s nejvyšším score, kterou načítá ze souboru highscores.txt. Také vypíše upozornění na možnost ukončení hry.
## Funkce Input()
-	Sleduje jestli uživatel stiskl w(nahoru) a(doleva) s (dolů) d (doprava) nebo x (ukončení hry)

-	Je ošetřena aby hráč v momentě kdy se had pohybuje nahoru nemohl zvolit směr dolů a podobně
## Funkce Logic()
-	Uložím souřadnice prvního členu ocasu do prevX a prevY, začátek ocasu posunu na pozici hlavy

-	Do tmpX a tmpY uložím souřadnice následujícího členu ocasu, tomuto následujícímu členu nastavím souřadnice prvního členu ocasu a jeho souřadnice uložím do prevX a prevY abych tuto odrážku mohl opakovat forloopem tolikrát, jaká je délka ocasu

-	Souřadnicím hlavy přičtu nebo odečtu X a Y souřadnice podle toho, jaké číslo jsem si uložil do proměnné direction na základě stisku kláves w/a/s/d

-	Dále kontroluji jestli hlava nemá totožné souřadnice s okrajem, jakoukoli částí ocasu nebo překážkou, v těchto případech se program ukončí

-	Pokud má hlava totožné souřadnice s ovocem, přičte se skóre, pokud je skóre násobek 50 přičte se lvl (max do 5). Ovoci přidělím náhodnou novou pozici a přičtu člen ocasu.
## Funkce UpdateHighScores()
-	Nejprve z highscores.txt načte uložená skóre do pole. Na konec seznamu přidá skóre kterého bylo dosaženo při aktuální hře. Poté bubble sortem seřadí všechny skóre. Zpět do souboru zapíše prvních 5, tedy 5 největších z nich. Po této úpravě vytiskne top 5 největších skóre. Na konci vypíše Game over jelikož to, že tato fukce přišla v programu na řadu znamená, že hráč prohrál
# main.c
-	Použití standardních knihoven stdio.h a stdlib.h, knihovna windows.h je třeba na funce jako je Sleep a SetConsoleCursorInfo, vlastní knihovna funkce.h
-	První část kódu slouží na skrytí kurzoru během hraní

-	Celá hra běží ve while loopu, prvně se nastaví funkcí Setup(), poté je další whileloop sloužící k tomu když aktuálně běží hra, opakuje se funkce Draw(), Input(), Logic() a Sleep(), ten nastavuje aktuální rychlost tím že na chvíli „uspí“ program na dobu danou aktuálním levlem. Po ukončení tohoto vnitřního whileloopu proběhne znova Draw() aby byl vykreslen nejaktuálnější stav hry po celou dobu kdy uživatel pracuje s touto fází hry a pak probíhá ještě UpdateHighScores.
-	Hra se poté ptá uživatele jestli chce hrát znovu(1) nebo ne(0), tím se nastaví PlayAgain na 0 a podmínka vnějšího whileloopu je zrušena. Na konci se odalokovává paměť a kurzor se opět zviditelňuje

