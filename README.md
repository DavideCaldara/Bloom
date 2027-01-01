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
7. Tocca l'invito al diario: si apre la sezione Diario. Andamento è ancora vuota, fino alla tappa 4.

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

## Regole di calcolo

Le regole di calcolo si controllano su dati inventati, in memoria; ogni riga deve iniziare con `ok`:

```powershell
.\build\desktop\bloom.exe --prova-calcoli | Out-Host
```

## Licenze

Il font [Nunito](font/Nunito.ttf) è distribuito con licenza [SIL Open Font License 1.1](font/OFL.txt).
