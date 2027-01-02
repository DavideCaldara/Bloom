# Bloom

App Android personale per segnare ogni giorno le piccole cose fatte per sé e tenere un diario. Funziona solo in locale: nessun account e nessuna chiamata di rete.

Stack: C++20, Qt 6.12 (Qt Quick), CMake. Requisiti, regole e tappe sono nella [specifica](documentazione/specifica.md).

## Requisiti

- Windows con Visual Studio (strumenti C++) e Qt 6.12.0 in `C:\Qt`, kit `msvc2022_64` e `android_arm64_v8a`.
- Per Android: JDK 21, Android SDK 36 con Build Tools 36.0.0, NDK 27.2.12479018.

## Desktop

```powershell
. .\strumenti\ambiente-msvc.ps1
```

```powershell
cmake --preset desktop
```

```powershell
cmake --build --preset desktop
```

```powershell
.\build\desktop\bloom.exe
```

## Android

Dopo aver attivato l'ambiente come sopra:

```powershell
cmake --preset android
```

```powershell
cmake --build --preset android-apk
```

L'APK di debug è in `build\android\android-build\build\outputs\apk\debug\`. Per quello firmato vedi [Firma e release Android](documentazione/rilascio-android.md).

## Provare la tappa 2

Se non hai attivato l'ambiente come in [Desktop](#desktop), aggiungi almeno le librerie di Qt al percorso del terminale: senza, la finestra non si apre.

```powershell
$env:PATH = "C:\Qt\6.12.0\msvc2022_64\bin;$env:PATH"
```

Per non toccare i dati veri usa un database di prova, fuori dal repository:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-prova.db"
```

1. L'app si apre vuota: saluto secondo l'ora, data, Bloom e l'invito ad aggiungere la prima abitudine.
2. Tocca «Aggiungi un'abitudine» e salva senza nome: compare un messaggio. Crea poi un'abitudine da fare con un minimo, una da fare senza minimo e una da evitare.
3. Tocca una riga: il cerchio si riempie con una piccola animazione e cambia la frase di Bloom. Un altro tocco toglie il segno.
4. Tieni premuta una riga: «Al minimo» compare solo per l'abitudine che lo ha descritto. Sceglilo, il cerchio resta a metà; un tocco lo completa.
5. Da «Gestisci» rinomina, sposta su e giù, archivia e ripristina. Oggi segue le modifiche.
6. Chiudi l'app e riaprila con lo stesso comando: abitudini, ordine e segni sono rimasti.
7. Tocca l'invito al diario: si apre la sezione Diario.

Sul telefono, in più: la barra in basso non finisce sotto i comandi di sistema, la tastiera non copre la finestra di una nuova abitudine, e il gesto «indietro» chiude la finestra o la pagina aperta, poi torna a Oggi.

## Provare la tappa 3

Con lo stesso percorso di Qt e un database di prova nuovo. `--adesso` fa partire l'orologio da un altro istante: serve per avere pagine di giorni diversi senza toccare l'ora di Windows. Usa solo testi inventati.

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-diario.db" --adesso 2027-01-10T22:00
```

1. Tocca l'invito al diario: la pagina è vuota, con la data del 10 gennaio.
2. Scrivi qualche riga e fermati: dopo circa un secondo e mezzo compare «Salvata». Se riprendi a scrivere, la scritta sparisce fino al salvataggio successivo.
3. Scegli un umore; toccalo di nuovo e si toglie. Lasciane uno scelto.
4. Torna a Oggi: l'invito è diventato «Rileggi la tua pagina di oggi».
5. Scrivi ancora una parola e chiudi subito la finestra, senza aspettare «Salvata». Riapri con lo stesso comando: la parola c'è.

Chiudi e riapri alle 2:58 della notte seguente:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-diario.db" --adesso 2027-01-11T02:58
```

6. Oggi e Diario sono ancora al 10 gennaio. Resta nel Diario e continua a scrivere per più di due minuti: la pagina non cambia.
7. Passa a Oggi e torna al Diario: ora è l'11 gennaio, con una pagina vuota.
8. Apri «Pagine passate»: c'è il 10 gennaio, con umore e inizio del testo. Riaprila, modificala e torna indietro: l'elenco segue la modifica. La pagina dell'11 non compare, perché è quella di oggi.
9. Riapri il 10 gennaio, cancella tutto il testo e togli l'umore: tornando indietro la pagina non c'è più.

Sul telefono, in più: scrivi una parola e, senza uno spazio dopo, passa a un'altra app e chiudi Bloom dalle app recenti; riaprendola la parola c'è. In una pagina lunga il punto in cui scrivi resta sopra la tastiera.

## Provare la tappa 4

Con lo stesso percorso di Qt e un database di prova nuovo. Prima si creano le abitudini all'inizio del mese:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-andamento.db" --adesso 2027-01-04T21:00
```

1. Apri Andamento: c'è «Qui vedrai i tuoi giorni di cura.».
2. In Oggi crea tre abitudini: «Uno» da fare con un minimo, «Due» da fare senza minimo, «Tre» da evitare. In Andamento la frase è «Sono qui, quando vuoi.», e i giorni dall'1 al 3 hanno solo il numero.

Chiudi e riapri il 20 gennaio:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-andamento.db" --adesso 2027-01-20T21:00
```

3. In Andamento tocca questi giorni e segnali nella finestra che si apre. Il colore cambia subito.

| Giorno | Segni | Colore atteso |
| --- | --- | --- |
| 5 | Uno al minimo (pressione lunga) | Chiaro |
| 6 | Uno | Chiaro, 1/3 esatto |
| 7 | Uno al minimo, Due | Medio |
| 8 | Uno, Due | Medio, 2/3 esatti |
| 11 | Uno al minimo, Due, Tre | Intenso |
| 12 | Tutte | Intenso |
| 19 | Due | Chiaro |

4. I giorni dal 21 in poi sono tenui e non si toccano. La frase è «Ti sei preso cura di te in uno degli ultimi 7 giorni.».
5. In Diario scegli un umore: in Andamento il 20 diventa chiaro e la frase dice «in 2 degli ultimi 7 giorni».
6. Tocca il 20 e segna «Uno»: anche Oggi lo mostra segnato. Toglilo da Oggi: Andamento lo segue.
7. Apri il calendario di «Uno»: «Giorni segnati nel mese: 6, di cui al minimo: 3», con i giorni 5, 7 e 11 pieni a metà. Tocca il 13 e scegli «Fatto»: il totale diventa 7.
8. Segna «Due» oggi, poi archiviala da «Gestisci». Nell'elenco di Andamento è in fondo, «In archivio». Nel suo calendario il 20 si vede ma non si tocca, e il totale è 6.
9. Ripristina «Due»: nel calendario il 20 si può di nuovo toccare.

Chiudi e riapri a febbraio:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-andamento.db" --adesso 2027-02-02T21:00
```

10. Andamento mostra febbraio. La freccia torna a gennaio e non va oltre; da gennaio si torna solo fino a febbraio.
11. Restringi la finestra al minimo: i sette giorni ci stanno ancora tutti.

Sul telefono, in più: i giorni si toccano bene con il dito e il gesto «indietro» chiude prima la finestra degli stati, poi quella del giorno.

## Provare la tappa 5

Con lo stesso percorso di Qt. `--simula-giorni N` riempie un database nuovo con un'abitudine inventata, segnata per N giorni fino a ieri: basta un tocco per arrivare al giorno dopo. Il file non deve esistere ancora, altrimenti compare una finestra di errore; per riaprire lo stesso database togli `--simula-giorni`.

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-stadi-0.db" --simula-giorni 0
```

1. Bloom è un seme che sorride. In Andamento, accanto alla frase, c'è «Bloom: Seme».
2. In Oggi tocca l'abitudine: il germoglio sfuma sul seme in circa un secondo e la frase è «Guarda, sono cresciuta un po'.».
3. Tocca di nuovo per togliere il segno: torna la frase del giorno, ma Bloom resta un germoglio.
4. Chiudi e riapri senza `--simula-giorni`: Bloom è ancora un germoglio, senza animazione.

Ripeti con gli altri stadi, cambiando il numero sia nel nome del file sia dopo `--simula-giorni`:

| Giorni simulati | All'apertura | Dopo il tocco |
| --- | --- | --- |
| 2 | Germoglio | Prime foglie |
| 6 | Prime foglie | Foglie nuove |
| 13 | Foglie nuove | Piantina |
| 29 | Piantina | In fiore, «Guarda, è spuntato un fiore.» |
| 59 | In fiore | In piena fioritura, «Guarda, sono tutta in fiore.» |

Poi la crescita che avviene fuori da Oggi:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-stadi-diario.db" --simula-giorni 29
```

5. Apri Diario senza segnare l'abitudine e scegli un umore. Vai in Andamento: c'è già «Bloom: In fiore».
6. Torna a Oggi: il fiore spunta adesso. Passa a un'altra sezione e torna: l'animazione non si ripete e c'è la frase del giorno.

Sul telefono, in più: l'animazione è fluida e, se usavi già l'app, Bloom si apre allo stadio dei giorni già segnati, senza animazione.

## Provare la tappa 6

Con lo stesso percorso di Qt e solo dati inventati. La reinstallazione si simula con due database: si esporta dal primo e si ripristina nel secondo. Se ripeti la prova, cambia i nomi dei file.

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-backup-a.db" --simula-giorni 29
```

1. In Oggi, in alto a destra, c'è l'ingranaggio. Aprilo: ci sono Esporta backup, Ripristina backup, Novità e la versione.
2. Apri Novità e torna indietro con Esc.
3. Torna a Oggi, apri il Diario, scrivi una riga inventata e, senza aspettare «Salvata», torna subito alle impostazioni. Tocca «Esporta backup»: compare l'avviso sul diario leggibile.
4. Tocca «Scegli dove»: il nome proposto è `bloom-` con la data di oggi. Salva il file fuori dal repository: compare «Backup salvato.».
5. Ripeti l'esportazione e annulla nel selettore: non compare nessun messaggio.

Chiudi e apri un'app vuota:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-backup-b.db"
```

6. In Oggi crea un'abitudine qualsiasi, per riconoscere i dati di prima.
7. In Impostazioni tocca «Ripristina backup» e scegli un file che non è un backup, per esempio un'immagine: viene rifiutato e i dati restano.
8. Scegli il backup del punto 4: la conferma dice che arriva fino a oggi. Annulla: non cambia nulla.
9. Sceglilo di nuovo e tocca «Ripristina»: resta solo «Chiudi Bloom», e nemmeno Esc toglie la finestra. Chiudi.
10. Riapri con lo stesso comando: compare «Backup ripristinato.». L'abitudine del punto 6 non c'è più; ci sono l'abitudine inventata, la pagina di oggi e Bloom in fiore.
11. Chiudi e riapri ancora: il messaggio non si ripete.

Esportazione, ripristino, file rifiutati ed errori si controllano anche da soli, in una cartella temporanea; ogni riga deve iniziare con `ok`:

```powershell
.\build\desktop\bloom.exe --prova-backup | Out-Host
```

### Sul telefono

**Disinstallare Bloom cancella tutti i dati.** Prima di farlo:

1. Esporta il backup e salvalo in una cartella del telefono fuori dall'app, per esempio Download.
2. Controlla con l'app dei file che ci sia e che non sia di 0 byte.
3. Copiane una seconda copia altrove, per esempio sul PC, fuori dal repository. Contiene il diario leggibile.
4. Senza disinstallare, prova a ripristinarlo: se la conferma mostra il giorno giusto, il file è buono. Tocca «Annulla».

Solo a questo punto disinstalla, reinstalla e ripristina il backup: abitudini, segni, diario e Bloom tornano com'erano. L'APK di debug e quello firmato hanno firme diverse: per passare dall'uno all'altro serve disinstallare.

In più: esporta una seconda volta scegliendo lo stesso file, se il selettore lo permette, e controlla che si possa ancora ripristinare; dopo «Chiudi Bloom» l'app si chiude davvero; il gesto «indietro» chiude la conferma e poi le pagine aperte.

## Provare la tappa 7

Con lo stesso percorso di Qt e un database di prova nuovo. Senza `--tema` vale la scelta nelle impostazioni, all'inizio Automatico, che qui segue Windows; `--tema chiaro` o `--tema scuro` lo forza all'avvio, senza salvarlo.

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-tema.db" --simula-giorni 29 --tema scuro
```

1. Oggi è scuro, con l'accento verde acqua. Bloom ha gli stessi colori di prima e il sorriso si vede bene.
2. Tocca l'abitudine: la spunta nel cerchio si legge e spunta il fiore. Apri «Gestisci» e crea un'abitudine con un minimo; in Oggi tienila premuta e scegli «Al minimo».
3. Nel Diario scrivi una riga inventata e scegli un umore: testo, umori e «Salva pagina» si leggono.
4. In Andamento i giorni con più cura sono i più luminosi, e la legenda segue lo stesso ordine. Apri un giorno, poi il calendario di un'abitudine.
5. In Impostazioni guarda l'avviso di «Esporta backup» e apri Novità: in cima c'è la versione attuale, la stessa in fondo alle impostazioni.

Chiudi e riapri lo stesso database con il tema chiaro: cambiano solo i suggerimenti nei campi, come «Nome», un po' più scuri di prima:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-tema.db" --tema chiaro
```

Poi senza `--tema`, per il cambio ad app aperta:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-tema.db"
```

6. Nel Diario scrivi una parola e, senza aspettare «Salvata», cambia la modalità dell'app in Impostazioni di Windows › Personalizzazione › Colori. I colori cambiano subito e il testo resta. Ripeti con una finestra aperta, per esempio «Nuova abitudine». Alla fine rimetti la modalità di prima.

Con la stessa finestra aperta:

7. In Impostazioni scegli Chiaro, poi Scuro: il tema cambia subito. Chiudi e riapri con lo stesso comando: la scelta è rimasta. Rimetti Automatico.
8. In «Gestisci» modifica un'abitudine e tocca «Colore e icona»: scegline uno per tipo, «Fatto», poi «Salva». Li ritrovi in Oggi, in Andamento e nella finestra di un giorno. Riapri: sono rimasti. Torna a Verde e «nessuna icona»: l'abitudine è come prima. «Annulla» non salva la scelta.
9. In «Gestisci» sposta una riga, archiviane una e ripristinala: le altre scorrono al loro posto.
10. Passa da una scheda all'altra e da un mese all'altro: il contenuto entra dal lato giusto. Segna un giorno passato: il colore sfuma.
11. In Oggi tocca un'abitudine: la riga cede appena e la frase di Bloom sfuma. Nel Diario sfumano anche l'umore scelto e «Salvata».

Chi usava già l'app ritrova abitudini, segni e diario: il database si aggiorna da solo alla prima apertura. Per provarlo usa il database di una tappa precedente.

Sul telefono, in più: con il tema scuro l'avvio ha lo sfondo scuro e passa all'app senza lampi; l'icona resta chiara; ora, batteria e comandi in basso si leggono nei due temi, anche cambiando tema dalle impostazioni rapide con Bloom aperta.

## Provare la 0.3.1

Con lo stesso percorso di Qt e un database di prova nuovo:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-correzioni.db" --simula-giorni 29
```

1. In Oggi restringi l'altezza della finestra e scorri: a destra non compare nessuna barra.
2. Apri il Diario: la pagina è vuota e si può scrivere subito. Scrivi qualche riga inventata, scegli un umore e tocca «Salva pagina»: si passa in lettura, con l'umore in un'etichetta.
3. Tocca il testo: non succede nulla. Tocca «Modifica»: il cursore è in fondo al testo e tornano gli umori.
4. Scrivi ancora una parola e, senza salvare, passa a Oggi e torna al Diario: la pagina è in lettura e la parola c'è.
5. Tocca «Modifica», cancella tutto, togli l'umore e salva: la pagina resta in modifica, perché è vuota.
6. In «Gestisci» dai un colore e una descrizione del minimo all'abitudine. Nel suo calendario, in Andamento, i giorni fatti hanno quel colore. Tocca un giorno e scegli «Al minimo»: metà casella ha lo stesso colore, più tenue. Il mosaico resta verde.
7. Rimetti il colore Verde: il calendario è come prima. Ripeti con `--tema scuro`, togliendo `--simula-giorni`.

Sul telefono, in più: in lettura un tocco sul testo non apre la tastiera; «Modifica» la apre e «Salva pagina» la chiude. Anche una pagina passata si apre in lettura.

## Provare la 0.3.2

Con lo stesso percorso di Qt e un database di prova nuovo:

```powershell
.\build\desktop\bloom.exe --database "$env:TEMP\bloom-barre.db" --simula-giorni 29
```

1. Nel Diario scrivi un testo inventato più lungo del riquadro e tocca «Salva pagina». Scorri: a destra non compare nessuna barra e il testo arriva fino in fondo.
2. Tocca «Modifica» e continua a scrivere in fondo: il cursore resta in vista.
3. Restringi l'altezza della finestra e scorri «Gestisci», Andamento, il calendario di un'abitudine, Impostazioni, Novità e l'elenco delle pagine passate: nessuna barra. Lo stesso nella finestra di un giorno aperta dal mosaico.

Sul telefono, in più: in modifica, con la tastiera aperta, il cursore resta in vista.

## Regole di calcolo

Le regole di calcolo si controllano su dati inventati, in memoria; ogni riga deve iniziare con `ok`:

```powershell
.\build\desktop\bloom.exe --prova-calcoli | Out-Host
```

## Licenze

Il font [Nunito](font/Nunito.ttf) è distribuito con licenza [SIL Open Font License 1.1](font/OFL.txt).
