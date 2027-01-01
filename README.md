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
7. Tocca l'invito al diario: si apre la sezione Diario, ancora vuota. Anche Andamento lo è, fino alla tappa 4.

Le regole di calcolo si controllano su dati inventati, in memoria; ogni riga deve iniziare con `ok`:

```powershell
.\build\desktop\bloom.exe --prova-calcoli | Out-Host
```

Sul telefono, in più: la barra in basso non finisce sotto i comandi di sistema, la tastiera non copre la finestra di una nuova abitudine, e il gesto «indietro» chiude la finestra o la pagina aperta, poi torna a Oggi.

## Licenze

Il font [Nunito](font/Nunito.ttf) è distribuito con licenza [SIL Open Font License 1.1](font/OFL.txt).
