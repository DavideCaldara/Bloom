import QtQuick

// Un contenuto appena cambiato entra sfumando, con un breve scorrimento laterale.
ParallelAnimation {
    id: entrata

    required property Item contenuto
    required property Translate spostamento

    // Verso 1 se arriva da destra, -1 se arriva da sinistra.
    function parti(verso: int): void {
        scorrimento.from = 48 * verso
        restart()
    }

    NumberAnimation {
        id: scorrimento
        target: entrata.spostamento
        property: "x"
        to: 0
        duration: 220
        easing.type: Easing.OutCubic
    }
    NumberAnimation {
        target: entrata.contenuto
        property: "opacity"
        from: 0
        to: 1
        duration: 220
        easing.type: Easing.OutCubic
    }
}
