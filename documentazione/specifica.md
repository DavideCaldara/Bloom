# Specifica di Bloom

Stato: **approvata il 1 gennaio 2027**.

## 1. Obiettivo

Bloom è un'app Android personale per segnare ogni giorno le piccole cose fatte per sé e tenere un diario. Una piantina, anche lei di nome Bloom, cresce con i giorni di cura.

L'app non deve far sentire in colpa: nessuna serie consecutiva da perdere, niente rosso, nessun rimprovero. Un giorno vuoto resta neutro e la piantina non regredisce mai.

## 2. Contenuto della prima versione

Compreso: abitudini personalizzabili, diario con umore, andamento mensile, calendario per abitudine, crescita di Bloom, backup e ripristino su file.

L'app parte senza abitudini: le crea chi la usa, da zero. Nel codice non ci sono abitudini predefinite.

Escluso per scelta: promemoria serale, blocco con PIN o impronta.

Rimandato: ricordi del diario, correlazioni con l'umore, note sul perché un'abitudine da evitare è capitata, abitudini previste solo in certi giorni della settimana.

## 3. Schermate

Navigazione in basso con tre voci: Oggi, Diario, Andamento. Le impostazioni si aprono da un'icona in Oggi.

### Oggi
- Saluto secondo l'ora, data, Bloom con una frase breve (testi qui sotto).
- Una riga per ogni abitudine attiva, con cerchio vuoto, mezzo o pieno.
- Un tocco alterna fatto e non segnato; da `minimo` passa a `fatto`. Una pressione lunga apre tutti gli stati disponibili.
- Senza abitudini, un invito calmo ad aggiungere la prima.
- Invito ad aprire la pagina di diario del giorno: porta alla sezione Diario. Se la pagina è già scritta, invita a rileggerla.
- Gestione delle abitudini: aggiungere, rinominare, riordinare, archiviare e ripristinare. Dopo la creazione si modificano nome e descrizione del minimo, non il tipo, che cambierebbe il senso dello storico. I nomi doppi sono ammessi. Un'abitudine nuova o ripristinata va in fondo all'elenco.
- L'icona delle impostazioni compare dalla tappa 6.

| Quando | Testo |
| --- | --- |
| Dalle 5 alle 12 | Buongiorno |
| Dalle 12 alle 18 | Buon pomeriggio |
| Dalle 18 alle 5 | Buonasera |
| Nessuna abitudine attiva | Ciao, sono Bloom. Cominciamo con calma. |
| Nessun segno oggi | Sono qui, senza fretta. |
| Almeno un segno | Un po' di cura c'è già. |
| Tutte segnate, anche al minimo | Che bella giornata di cura. |
| Invito senza abitudini | Qui c'è spazio per le tue piccole cose. Quando vuoi, aggiungi la prima. |
| Invito al diario | Vuoi scrivere due righe su oggi? |
| Invito al diario, a pagina già scritta | Rileggi la tua pagina di oggi |

### Diario
- Umore facoltativo: Pesante, Così così, Sereno. Un secondo tocco sull'umore scelto lo toglie.
- Campo di testo a tutta pagina, senza limite di lunghezza.
- Pulsante «Salva pagina», più salvataggio automatico dopo una pausa di un secondo e mezzo nella scrittura, cambiando sezione o pagina, chiudendo la finestra e quando l'app va in secondo piano. Accanto al pulsante una scritta discreta dice quando la pagina è salvata.
- Se il salvataggio non riesce, il testo resta sullo schermo e si può riprovare.
- Una pagina svuotata, senza testo né umore, viene tolta, anche se è di un giorno passato.
- Se la giornata finisce mentre si scrive, il testo resta nella pagina aperta. Quella nuova compare rientrando nella sezione Diario o riportando l'app in primo piano.
- «Pagine passate»: elenco dalla più recente; ogni pagina si può riaprire e modificare. Ci sono solo i giorni precedenti che hanno già una pagina, ognuno con data, umore se c'è e inizio del testo.

| Dove | Testo |
| --- | --- |
| Sopra l'umore | Come ti senti? |
| Campo vuoto, oggi | Scrivi quello che vuoi, anche poco. |
| Campo vuoto, giorno passato | Scrivi quello che vuoi ricordare. |
| Nessuna pagina passata | Qui ritroverai le pagine dei giorni passati. |
| Pagina passata senza testo | Solo l'umore |
| Pagina salvata | Salvata |
| Salvataggio non riuscito | Non è stato possibile salvare. Il testo è ancora qui: puoi riprovare. |

### Andamento
- Mese a mosaico, settimana da lunedì, con passaggio ai mesi precedenti.
- Frase sulla costanza e stadio raggiunto da Bloom.
- Collegamento al calendario per abitudine: si sceglie l'abitudine e si vedono i giorni fatti (pieno), al minimo (mezzo) e non segnati (chiaro), con il totale del mese. Il totale comprende i giorni al minimo.
- Toccando un giorno passato si possono correggere i segni.

### Impostazioni
- Esporta backup, ripristina backup, versione e novità.

## 4. Regole di calcolo

| Regola | Definizione |
| --- | --- |
| Stati | `fatto`, `minimo`, oppure nessun segno |
| Quando c'è `minimo` | Solo per le abitudini da fare con una descrizione del minimo. Se la descrizione viene tolta, i segni già messi restano |
| Abitudine da evitare | Ammette solo `fatto` (mostrato come «riuscito») o nessun segno |
| Abitudine attiva in un giorno | Creata in quel giorno o prima, e non archiviata: conta fino al giorno prima dell'archiviazione. Un segno messo il giorno dell'archiviazione resta nello storico e vale per il giorno di cura, ma non entra nel punteggio |
| Ripristino | Svuota `archiviata_il`: i giorni passati in archivio tornano a contare come attivi |
| Pagina di diario valida | Contiene testo non vuoto o un umore |
| Giorno di cura | Almeno un segno, anche `minimo`, oppure una pagina valida |
| Costanza | Giorni di cura negli ultimi 7, oggi compreso. Nella prima settimana il totale è il numero di giorni dal primo utilizzo |
| Primo utilizzo | La data più vecchia tra creazione delle abitudini, segni e pagine di diario. Si ricava, non si memorizza |
| Punteggio del giorno | Somma dei segni (`fatto` = 1, `minimo` = 0,5) divisa per le abitudini attive; senza abitudini attive vale 0 |
| Colore del mosaico | Neutro: nessuna cura. Chiaro: punteggio fino a 1/3, o solo diario. Medio: oltre 1/3 e fino a 2/3. Intenso: oltre 2/3 |
| Passi di Bloom | Numero totale di giorni di cura, senza scendere mai sotto il massimo già raggiunto |
| Stadi di Bloom | Nuovo stadio a 1, 3, 7, 14, 30 e 60 passi. Il fiore compare a 30 |
| Cambio di giorno | Alle 3 di notte, ora locale, in tutta l'app: prima delle 3 la giornata è ancora quella di ieri. I giorni passati si possono modificare, quelli futuri no |

Archiviare un'abitudine la toglie da Oggi e conserva lo storico.

## 5. Dati

SQLite nella cartella privata dell'app. Date come testo `AAAA-MM-GG`, locali e senza fuso; indicano la giornata dell'app, che finisce alle 3. `aggiornata_il` è la data e ora reale del salvataggio, `AAAA-MM-GGThh:mm:ss`. Schema modificato solo con migrazioni numerate (`PRAGMA user_version`), eseguite in transazione.

| Tabella | Colonne principali | Vincoli |
| --- | --- | --- |
| `abitudini` | `id`, `nome`, `tipo` (`da_fare`, `da_evitare`), `descrizione_minimo`, `ordine`, `creata_il`, `archiviata_il` | `nome` non vuoto |
| `segni` | `abitudine_id`, `data`, `stato` (`fatto`, `minimo`) | Chiave `abitudine_id` + `data` |
| `pagine_diario` | `data`, `umore` (`pesante`, `cosi_cosi`, `serena` per Sereno, o nullo), `testo`, `aggiornata_il` | Chiave `data` |
| `stato_bloom` | `passi_massimi` | Una sola riga. Creata dalla prima migrazione, usata dalla tappa 5 |

Un giorno non segnato non ha righe in `segni`. Punteggio, costanza e colori si calcolano, non si memorizzano.

Il backup è una copia completa del database. Prima del ripristino si controllano integrità e versione dello schema. Il file non è cifrato e contiene il diario leggibile: l'app lo dice prima dell'esportazione. Il backup automatico di Android è disattivato.

## 6. Architettura

```
QML → ViewModel → Servizi → Dominio → Repository (interfacce) → SQLite
```

- C++20, Qt 6.12 con Qt Quick, CMake, QtSql. Nessuna dipendenza oltre a Qt.
- Dominio in C++ senza header di Qt, con orologio iniettabile.
- Nessuna logica di calcolo in QML.
- Nessuna chiamata di rete.
- Android 9 o successivo, `arm64-v8a`, target API 36. Build desktop Windows per sviluppo e prove.
- Pacchetto `it.personale.bloom`. Non si cambia dopo la prima installazione.
- Struttura, migrazioni, backup e workflow si adattano da AppBilancio, dello stesso autore.

## 7. Design

Atmosfera calma: un solo accento verde, riquadri grandi e arrotondati, una piccola animazione quando si segna un'abitudine.

| Uso | Colore |
| --- | --- |
| Sfondo | `#E8F0EC` |
| Riquadri e giorno neutro | `#F8FBF9` |
| Testo | `#22403A` |
| Testo secondario | `#4F6A63` |
| Accento | `#35705A` |
| Voce di navigazione attiva | `#CBDFD5` |
| Mosaico chiaro, medio, intenso | `#BFE0C8`, `#7DB496`, `#4F8F72` |
| Umore Pesante, Così così, Sereno | `#D9DEEA`, `#E4E8DC`, `#CFE6D6` |

Font Nunito, incluso nell'app. Titoli 28 px, testo 15–17 px, aree da toccare alte almeno 44 px. Il tema scuro si definisce nella tappa 7.

Disegno di riferimento della piantina: [bloom.svg](bloom.svg). Gli altri stadi si disegnano nella tappa 5.

## 8. Tappe

| Tappa | Contenuto | Fatto quando |
| --- | --- | --- |
| 0 | Specifica e regole di lavoro | I documenti sono approvati |
| 1 | Progetto CMake, tre sezioni vuote, tema, icona, firma e workflow | L'APK `v0.1.0-prova1` creato da GitHub si apre sul telefono |
| 2 | Database, Oggi, gestione delle abitudini | Da un'app vuota si crea un'abitudine, e i segni restano dopo il riavvio |
| 3 | Diario e pagine passate | Il testo resta anche se Android chiude l'app |
| 4 | Andamento e calendario per abitudine | I conteggi coincidono con un mese di dati inventati |
| 5 | Stadi e animazione di Bloom | Simulando 60 giorni di cura compaiono tutti gli stadi |
| 6 | Backup, ripristino e pagina Novità | Un backup si riapre dopo la reinstallazione |
| 7 | Rifiniture, tema scuro, versione 0.2.0 | L'app è pronta per due settimane di uso vero |

## 9. Prove e release

Come in AppBilancio non ci sono test automatici: ogni tappa si prova a mano sul desktop e poi sul telefono. `--prova-calcoli` controlla le regole della sezione 4 su dati inventati, `--database` usa un file di prova, `--adesso AAAA-MM-GGThh:mm` fa partire l'orologio da un altro istante.

La release parte solo con un tag `vX.Y.Z` (o `vX.Y.Z-provaN`) uguale a `VERSION` in `CMakeLists.txt`. GitHub Actions compila, firma e pubblica l'APK. Il tag si invia solo dopo conferma.

Il keystore è nuovo, solo per Bloom, e sta fuori dal repository. Secret richiesti: `KEYSTORE_BASE64`, `KEYSTORE_PASSWORD`, `KEYSTORE_ALIAS` e, solo se diversa, `KEY_PASSWORD`.
