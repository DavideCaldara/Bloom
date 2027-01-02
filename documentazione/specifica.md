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
- Ogni abitudine può avere un colore e un'icona, facoltativi, scelti quando si crea o si modifica. Il colore tinge il cerchio e l'icona; si vedono in Oggi, nella gestione, nell'elenco di Andamento e nella finestra di un giorno. Nel calendario dell'abitudine colora i giorni segnati, più tenue quelli al minimo; il mosaico, che le riunisce tutte, resta verde.
- Quando Bloom passa a un nuovo stadio, il disegno nuovo sfuma sul vecchio con una lieve crescita, in circa un secondo. Non ci sono altre animazioni di Bloom, nemmeno al tocco.
- Il passaggio si vede in Oggi, una volta sola: se avviene altrove, al ritorno in Oggi. Se si saltano più stadi si vede solo il passaggio all'ultimo. Se l'app si chiude prima, alla riapertura Bloom è già cresciuta, senza animazione.
- La frase della crescita sostituisce quella del giorno finché non si esce da Oggi o non si tocca un'abitudine.

| Quando | Testo |
| --- | --- |
| Dalle 5 alle 12 | Buongiorno |
| Dalle 12 alle 18 | Buon pomeriggio |
| Dalle 18 alle 5 | Buonasera |
| Nessuna abitudine attiva | Ciao, sono Bloom. Cominciamo con calma. |
| Nessun segno oggi | Sono qui, senza fretta. |
| Almeno un segno | Un po' di cura c'è già. |
| Tutte segnate, anche al minimo | Che bella giornata di cura. |
| Bloom è cresciuta | Guarda, sono cresciuta un po'. |
| Bloom arriva a 30 passi | Guarda, è spuntato un fiore. |
| Bloom arriva a 60 passi | Guarda, sono tutta in fiore. |
| Invito senza abitudini | Qui c'è spazio per le tue piccole cose. Quando vuoi, aggiungi la prima. |
| Invito al diario | Vuoi scrivere due righe su oggi? |
| Invito al diario, a pagina già scritta | Rileggi la tua pagina di oggi |

### Diario
- Umore facoltativo: Pesante, Così così, Sereno. Un secondo tocco sull'umore scelto lo toglie.
- Campo di testo a tutta pagina, senza limite di lunghezza.
- Una pagina già scritta, di oggi o passata, si apre in lettura: testo e umore scelto si vedono ma non cambiano al tocco. «Modifica» permette di scrivere, con il cursore in fondo al testo; «Salva pagina» riporta in lettura, e così uscire dalla sezione e rientrarci. Una pagina vuota si apre subito in modifica.
- Pulsante «Salva pagina», in modifica, più salvataggio automatico dopo una pausa di un secondo e mezzo nella scrittura, cambiando sezione o pagina, chiudendo la finestra e quando l'app va in secondo piano. Accanto al pulsante una scritta discreta dice quando la pagina è salvata.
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
| Pagina senza testo, in lettura e nell'elenco | Solo l'umore |
| Pagina salvata | Salvata |
| Salvataggio non riuscito | Non è stato possibile salvare. Il testo è ancora qui: puoi riprovare. |

### Andamento
- Mese a mosaico, settimana da lunedì, con passaggio ai mesi precedenti fino a quello del primo utilizzo, e in avanti fino al mese in corso. Sotto, una riga discreta con la legenda dei colori.
- I giorni futuri sono molto tenui e non si toccano. Quelli prima del primo utilizzo hanno solo il numero, senza casella, e non si modificano. Le caselle fuori dal mese sono vuote.
- Frase sulla costanza (testi qui sotto). Accanto, il disegno di Bloom e il nome dello stadio raggiunto. Non si mostrano il numero di passi né quanto manca allo stadio successivo.
- Toccando oggi o un giorno passato si apre una finestra con le abitudini attive quel giorno, da segnare con gli stessi tocchi di Oggi. Non c'è un collegamento alla pagina di diario.
- Calendario per abitudine: si sceglie l'abitudine da un elenco, con quelle archiviate in fondo, e si vedono i giorni fatti (pieno), al minimo (mezzo) e non segnati (chiaro), con il totale del mese. Il totale comprende i giorni al minimo. Mosaico e calendario mostrano lo stesso mese.
- Toccando un giorno del calendario si sceglie lo stato di quella sola abitudine. I giorni in cui non era attiva hanno solo il numero e non si modificano; un segno del giorno dell'archiviazione si vede e conta nel totale, ma non si modifica.

| Quando | Testo |
| --- | --- |
| App mai usata | Qui vedrai i tuoi giorni di cura. |
| Nessun giorno di cura | Sono qui, quando vuoi. |
| Primo giorno | Oggi ti sei preso cura di te. |
| Alcuni giorni | Ti sei preso cura di te in 5 degli ultimi 7 giorni. |
| Un giorno solo | Ti sei preso cura di te in uno degli ultimi 7 giorni. |
| Tutti i giorni | Ti sei preso cura di te in tutti gli ultimi 7 giorni. |
| Prima settimana | Come sopra, con «dei primi 3 giorni» o «tutti i primi 3 giorni» |
| Stadio di Bloom | Bloom: Prime foglie |
| Legenda | Un po' di cura, Tanta cura |
| Giorno senza abitudini attive | Quel giorno non c'erano abitudini attive. |
| Totale del mese | Giorni segnati nel mese: 12, di cui al minimo: 5 |
| Mese senza segni | Qui vedrai i giorni segnati. |

### Impostazioni
- L'icona a ingranaggio in Oggi, in alto a destra, apre una pagina sola: tema, esporta backup, ripristina backup, novità e, in fondo, la versione.
- **Tema:** Automatico, che segue il telefono ed è la scelta iniziale, Chiaro o Scuro. Si ricorda sul telefono, in un file accanto al database: non entra nel backup.
- **Esporta backup:** dopo l'avviso si sceglie dove salvare il file con il selettore di sistema, senza permessi. Il nome proposto è `bloom-AAAA-MM-GG.db`, con la giornata dell'app.
- **Ripristina backup:** si sceglie un file qualsiasi; se è un backup valido, la conferma dice l'ultimo giorno con un segno o una pagina di diario, senza mostrarne il testo. Dopo la conferma si può solo chiudere l'app: i dati si sostituiscono alla riapertura, che ne dice l'esito.
- Prima di esportare o ripristinare si salva il diario. Se non riesce, ci si ferma e lo si dice.
- **Novità:** elenco delle versioni e di cosa è cambiato, dalla più recente. Si apre solo dalle impostazioni, mai da sola.

| Dove | Testo |
| --- | --- |
| Tema | In automatico segue quello del telefono. |
| Esporta backup | Salva una copia dei tuoi dati in un file. |
| Ripristina backup | Riprendi i dati da un file salvato. |
| Novità | Cosa c'è in questa versione. |
| Prima di esportare | Il file contiene tutto, anche il diario, e non è cifrato: chi lo apre può leggerlo. Conservalo in un posto sicuro. |
| Esportazione riuscita | Backup salvato. |
| Esportazione non riuscita | Non è stato possibile salvare il backup. I tuoi dati sono ancora qui: puoi riprovare. |
| Diario non salvato | L'ultima pagina di diario non è ancora salvata. Riprova dalla sezione Diario, poi torna qui. |
| Ripristinare questo backup? | Arriva fino a domenica 10 gennaio 2027. Prenderà il posto di tutto quello che c'è ora in Bloom, diario compreso. Se vuoi tenere i dati attuali, esportali prima. |
| Nella conferma, senza segni né pagine | Non contiene ancora giorni segnati né pagine di diario. |
| Nella conferma, backup vuoto | Questo backup è vuoto. |
| Il backup è pronto | Chiudi Bloom e riaprila: troverai i dati del backup. |
| Alla riapertura, riuscito | Backup ripristinato. |
| Alla riapertura, non riuscito | Non è stato possibile ripristinare il backup. I tuoi dati di prima sono ancora qui. |
| File non valido | Questo file non è un backup di Bloom, oppure è danneggiato. I tuoi dati non sono cambiati. |
| Backup troppo recente | Questo backup viene da una versione più recente di Bloom. Aggiorna l'app e riprova. |
| File non leggibile | Non è stato possibile leggere il file. I tuoi dati non sono cambiati. |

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
| Passi di Bloom | Numero totale di giorni di cura, senza scendere mai sotto il massimo già raggiunto, salvo ripristinando un backup. Il massimo si salva subito: togliere un segno appena messo non toglie il passo |
| Stadi di Bloom | Sette: Seme all'inizio, Germoglio a 1 passo, Prime foglie a 3, Foglie nuove a 7, Piantina a 14, In fiore a 30, In piena fioritura a 60 |
| Cambio di giorno | Alle 3 di notte, ora locale, in tutta l'app: prima delle 3 la giornata è ancora quella di ieri. I giorni passati si possono modificare, quelli futuri no |

Archiviare un'abitudine la toglie da Oggi e conserva lo storico.

## 5. Dati

SQLite nella cartella privata dell'app. Date come testo `AAAA-MM-GG`, locali e senza fuso; indicano la giornata dell'app, che finisce alle 3. `aggiornata_il` è la data e ora reale del salvataggio, `AAAA-MM-GGThh:mm:ss`. Schema modificato solo con migrazioni numerate (`PRAGMA user_version`), eseguite in transazione.

| Tabella | Colonne principali | Vincoli |
| --- | --- | --- |
| `abitudini` | `id`, `nome`, `tipo` (`da_fare`, `da_evitare`), `descrizione_minimo`, `ordine`, `creata_il`, `archiviata_il`, `colore`, `icona` | `nome` non vuoto |
| `segni` | `abitudine_id`, `data`, `stato` (`fatto`, `minimo`) | Chiave `abitudine_id` + `data` |
| `pagine_diario` | `data`, `umore` (`pesante`, `cosi_cosi`, `serena` per Sereno, o nullo), `testo`, `aggiornata_il` | Chiave `data` |
| `stato_bloom` | `passi_massimi` | Una sola riga. Creata dalla prima migrazione, usata dalla tappa 5. Chi usava già l'app parte dai passi ricavati dallo storico |

`colore` e `icona` sono nomi del catalogo dell'app (sezione 7), nulli se non scelti: aggiunti dalla migrazione 2, che non tocca i dati esistenti. Un nome sconosciuto vale come nessuna scelta.

Un giorno non segnato non ha righe in `segni`. Punteggio, costanza e colori si calcolano, non si memorizzano.

Il backup è una copia completa del database. Il file non è cifrato e contiene il diario leggibile: l'app lo dice prima dell'esportazione. Il backup automatico di Android è disattivato.

Prima del ripristino si controllano, su una copia nella cartella privata, integrità, tabelle, versione dello schema e contenuto. Un backup con uno schema più vecchio si accetta e si aggiorna con le migrazioni; uno più recente dell'app si rifiuta. Un backup vuoto si accetta, ma la conferma lo dice.

Il ripristino sostituisce tutti i dati, senza unirli, compresi i passi di Bloom anche se sono meno. Si applica all'avvio, prima di aprire il database: i dati di prima restano al loro posto finché il backup non è stato controllato di nuovo, poi la sostituzione avviene in un colpo solo. Si tenta una volta sola, e non resta una copia dei dati sostituiti.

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

Atmosfera calma: un solo accento verde, riquadri grandi e arrotondati, animazioni brevi e discrete. Gli altri colori servono solo a distinguere le abitudini di chi li sceglie.

| Uso | Tema chiaro | Tema scuro |
| --- | --- | --- |
| Sfondo | `#E8F0EC` | `#141719` |
| Riquadri e giorno neutro | `#F8FBF9` | `#1F2427` |
| Testo | `#22403A` | `#E8ECEA` |
| Testo secondario | `#4F6A63` | `#A3AAA8` |
| Accento | `#35705A` | `#5FD4B0` |
| Testo sui pulsanti pieni | `#FFFFFF` | `#141719` |
| Voce di navigazione attiva | `#CBDFD5` | `#17382F` |
| Velo dietro le finestre | `#303030` al 60% | `#000000` al 60% |
| Mosaico chiaro, medio, intenso | `#BFE0C8`, `#7DB496`, `#478167` | `#1D4A3E`, `#2A725E`, `#5FD4B0` |
| Numero del giorno su intenso | `#FFFFFF` | `#141719` |
| Umore Pesante, Così così, Sereno | `#D9DEEA`, `#E4E8DC`, `#CFE6D6` | `#363D54`, `#43463A`, `#1F4F42` |
| Gambo di Bloom | `#35705A` | `#4FA88C` |
| Ombra di Bloom | `#B5CFC2` | `#14181A` |
| Viso di Bloom | `#22403A` | uguale |
| Petali e centro dei fiori di Bloom | `#F2C3AE`, `#F3DC9A` | uguali |

Il tema cambia subito, anche con l'app aperta. La schermata di avvio segue sempre il telefono, anche se nell'app si sceglie un altro tema. I colori scuri vengono da AppBilancio, senza il rosso. Nel tema scuro «Tanta cura» è il colore più luminoso. I testi hanno un contrasto di almeno 4,5:1, esclusi i giorni che non si toccano.

| Colore di un'abitudine | Tema chiaro | Tema scuro |
| --- | --- | --- |
| Verde, senza scelta (nel calendario, i verdi del mosaico) | `#35705A` | `#5FD4B0` |
| Azzurro | `#2F6F9F` | `#8CC4F0` |
| Lilla | `#7458A8` | `#C3A6EE` |
| Malva | `#96487F` | `#E6A3CE` |
| Pesca | `#A65A2A` | `#F2B48E` |
| Miele | `#826400` | `#E3C66A` |

Nel calendario un giorno al minimo usa il colore dell'abitudine al 50% sul riquadro, al 40% nel tema scuro.

Icone delle abitudini: foglia, goccia, mela, tazza, movimento, cuore, luna, sole, libro, matita, musica, telefono, casa.

Animazioni, tra 100 e 280 millisecondi salvo la crescita di Bloom: il segno di un'abitudine, il passaggio tra schede e tra mesi con un breve scorrimento, il colore di un giorno appena segnato, la scelta dell'umore, la frase di Bloom, la scritta «Salvata», le righe in gestione che scorrono al loro posto, righe e pulsanti che cedono appena sotto il dito.

Tutte le schermate, compresi i dialoghi e la pagina del diario, scorrono senza barra laterale.

Font Nunito, incluso nell'app. Titoli 28 px, testo 15–17 px, aree da toccare alte almeno 44 px.

Il mosaico sta direttamente sullo sfondo, senza riquadro. Sugli schermi stretti i suoi margini laterali si riducono, così ogni giorno resta un'area di almeno 44 px.

Disegno di riferimento della piantina: [bloom.svg](bloom.svg), che è lo stadio Piantina. Gli altri stadi riprendono le stesse forme: prima più piccola e con meno foglie, poi con un fiore e infine con tre. Bloom sorride in tutti gli stadi. Icona e schermata di avvio non cambiano con lo stadio. Nel tema scuro l'avvio ha lo sfondo scuro con la stessa piantina; l'icona resta chiara.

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
| 7 | Rifiniture, tema scuro, animazioni, colore e icona delle abitudini, versione 0.3.0 | L'app è pronta per due settimane di uso vero |

## 9. Prove e release

Come in AppBilancio non ci sono test automatici: ogni tappa si prova a mano sul desktop e poi sul telefono. `--prova-calcoli` controlla le regole della sezione 4 su dati inventati, `--prova-backup` controlla esportazione e ripristino su file temporanei, `--database` usa un file di prova, `--adesso AAAA-MM-GGThh:mm` fa partire l'orologio da un altro istante, `--simula-giorni N` riempie un database nuovo, indicato con `--database`, con N giorni di cura inventati fino a ieri, `--tema chiaro|scuro` forza un tema al posto di quello di sistema.

La release parte solo con un tag `vX.Y.Z` (o `vX.Y.Z-provaN`) uguale a `VERSION` in `CMakeLists.txt`. GitHub Actions compila, firma e pubblica l'APK. Il tag si invia solo dopo conferma.

Il keystore è nuovo, solo per Bloom, e sta fuori dal repository. Secret richiesti: `KEYSTORE_BASE64`, `KEYSTORE_PASSWORD`, `KEYSTORE_ALIAS` e, solo se diversa, `KEY_PASSWORD`.
