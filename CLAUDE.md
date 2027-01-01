# CLAUDE.md

Bloom è un'app Android personale per abitudini quotidiane e diario. Stack: C++20, Qt 6.12 (Qt Quick), CMake, SQLite.

## Fonte di verità
- `documentazione/specifica.md` contiene requisiti, regole, schema e tappe. Rileggi le sezioni pertinenti prima di ogni lavoro; in caso di conflitto vale la specifica.
- I punti segnati con (P) sono proposte: chiedi conferma prima di basarci codice.

## Come lavorare
- Una tappa per volta, su un ramo dedicato, mai direttamente su `main`.
- Un lavoro è finito quando compila senza errori né warning nuovi e ci sono i passi per provarlo a mano.
- Non cambiare schema o regole di calcolo senza conferma; aggiorna la specifica nello stesso commit.
- Crea e invia tag solo se richiesto: un tag pubblica una release.
- Codice, commenti, commit, documentazione e interfaccia in italiano; messaggi di commit al presente.

## Vincoli
- Dominio senza header di Qt; nessuna logica di calcolo in QML; database solo tramite repository.
- Nessuna chiamata di rete e nessuna dipendenza oltre a Qt, salvo richiesta.
- Tono dell'app: mai colpevolizzante, niente rosso, niente serie consecutive.
- Il repository è pubblico: mai committare keystore, password, database, backup, pagine di diario o altri dati personali.
