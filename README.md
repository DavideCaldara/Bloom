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

## Provare la tappa 1

1. Avvia l'app: si apre su Oggi, con sfondo verde chiaro e font Nunito.
2. Tocca Diario e Andamento: cambiano titolo, frase e voce evidenziata.
3. Sul telefono controlla l'icona, la schermata di avvio e che la barra in basso non finisca sotto i comandi di sistema.
4. Sul telefono, da Diario o Andamento il gesto «indietro» torna a Oggi; da Oggi esce dall'app.

## Licenze

Il font [Nunito](font/Nunito.ttf) è distribuito con licenza [SIL Open Font License 1.1](font/OFL.txt).
