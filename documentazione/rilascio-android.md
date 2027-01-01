# Firma e release Android

L'APK firmato lo crea GitHub quando si invia un tag uguale a `VERSION` in `CMakeLists.txt`, per esempio `v0.1.0` o `v0.1.0-prova1`. Le prove diventano pre-release.

## 1. Creare il keystore (una volta sola)

Il keystore è solo per Bloom e sta fuori dal repository. Se si perde, o se ne dimentica la password, non si può più aggiornare l'app installata: bisogna disinstallarla, perdendo i dati. Conservane una copia sicura insieme alla password.

```powershell
New-Item -ItemType Directory -Force "$env:USERPROFILE\Documents\Chiavi"
```

```powershell
& "$env:LOCALAPPDATA\Programs\jdk-21\bin\keytool.exe" -genkeypair -v -storetype PKCS12 -keystore "$env:USERPROFILE\Documents\Chiavi\bloom.keystore" -alias bloom -keyalg RSA -keysize 4096 -validity 10000 -dname "CN=Bloom"
```

`keytool` chiede solo la password, due volte; mentre la scrivi non compare nulla. Il certificato dell'APK è pubblico: contiene soltanto il nome «Bloom», nessun dato personale.

## 2. Inserire i secret su GitHub

Nel repository: **Settings › Secrets and variables › Actions › New repository secret**.

| Secret | Valore |
| --- | --- |
| `KEYSTORE_BASE64` | Il keystore in base64, copiato negli appunti dal comando qui sotto |
| `KEYSTORE_PASSWORD` | La password scelta |
| `KEYSTORE_ALIAS` | `bloom` |

`KEY_PASSWORD` serve solo se la chiave ha una password diversa da quella del keystore: con il comando qui sopra non serve.

```powershell
[Convert]::ToBase64String([IO.File]::ReadAllBytes("$env:USERPROFILE\Documents\Chiavi\bloom.keystore")) | Set-Clipboard
```

## 3. Pubblicare

Il tag si invia solo dopo conferma, sul commit da pubblicare:

```powershell
git tag v0.1.0-prova1
```

```powershell
git push origin v0.1.0-prova1
```

L'avanzamento è nella scheda **Actions**, l'APK finito in **Releases**.

## 4. Installare

Dal telefono apri la release, scarica `bloom-0.1.0-prova1.apk` e aprilo. Android chiede di consentire l'installazione da questa origine.

Un APK di debug e uno firmato hanno firme diverse: per passare dall'uno all'altro bisogna disinstallare l'app, e i dati si perdono.
