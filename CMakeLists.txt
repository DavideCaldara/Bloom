cmake_minimum_required(VERSION 3.25)

project(Bloom
    VERSION 0.3.1
    DESCRIPTION "App personale per abitudini quotidiane e diario"
    LANGUAGES CXX)

# Codice versione di Android ricavato dalla versione: 0.3.0 -> 300, 1.2.3 -> 10203.
# Cresce da solo a ogni rilascio, purché MINOR e PATCH restino sotto 100.
math(EXPR BLOOM_CODICE_VERSIONE
    "${PROJECT_VERSION_MAJOR} * 10000 + ${PROJECT_VERSION_MINOR} * 100 + ${PROJECT_VERSION_PATCH}")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.12 REQUIRED COMPONENTS Quick QuickControls2 Sql)

qt_standard_project_setup(REQUIRES 6.12)

# Avvisi del compilatore per tutti i target del progetto.
function(bloom_imposta_avvisi target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# Dominio: C++ puro, non vede nemmeno gli header di Qt.
add_library(bloom_dominio STATIC
    src/dominio/abitudine.cpp
    src/dominio/abitudine.h
    src/dominio/accoglienza.cpp
    src/dominio/accoglienza.h
    src/dominio/andamento.cpp
    src/dominio/andamento.h
    src/dominio/backup.h
    src/dominio/bloom.cpp
    src/dominio/bloom.h
    src/dominio/data.cpp
    src/dominio/data.h
    src/dominio/diario.cpp
    src/dominio/diario.h
    src/dominio/orologio.cpp
    src/dominio/orologio.h
    src/dominio/repository.h
)
target_include_directories(bloom_dominio PUBLIC src)
set_target_properties(bloom_dominio PROPERTIES AUTOMOC OFF AUTOUIC OFF AUTORCC OFF)
bloom_imposta_avvisi(bloom_dominio)

# Dati: implementazione SQLite dei repository e orologio di sistema.
add_library(bloom_dati STATIC
    src/dati/archiviosqlite.cpp
    src/dati/archiviosqlite.h
    src/dati/backupsqlite.cpp
    src/dati/backupsqlite.h
    src/dati/migrazioni.cpp
    src/dati/migrazioni.h
    src/dati/orologiosistema.cpp
    src/dati/orologiosistema.h
    src/dati/provabackup.cpp
    src/dati/provabackup.h
    src/dati/repositorysqlite.cpp
    src/dati/repositorysqlite.h
    src/dati/utilsql.cpp
    src/dati/utilsql.h
)
target_link_libraries(bloom_dati PUBLIC bloom_dominio Qt6::Core Qt6::Sql)
bloom_imposta_avvisi(bloom_dati)

# Servizi: C++ puro, parlano col dominio e con le interfacce dei repository.
add_library(bloom_servizi STATIC
    src/servizi/servizioabitudini.cpp
    src/servizi/servizioabitudini.h
    src/servizi/servizioandamento.cpp
    src/servizi/servizioandamento.h
    src/servizi/serviziobackup.cpp
    src/servizi/serviziobackup.h
    src/servizi/serviziobloom.cpp
    src/servizi/serviziobloom.h
    src/servizi/serviziodiario.cpp
    src/servizi/serviziodiario.h
    src/servizi/servizioprovacalcoli.cpp
    src/servizi/servizioprovacalcoli.h
    src/servizi/serviziosegni.cpp
    src/servizi/serviziosegni.h
)
target_link_libraries(bloom_servizi PUBLIC bloom_dominio)
set_target_properties(bloom_servizi PROPERTIES AUTOMOC OFF AUTOUIC OFF AUTORCC OFF)
bloom_imposta_avvisi(bloom_servizi)

qt_add_executable(bloom
    src/main.cpp
    src/viewmodel/abitudiniviewmodel.cpp
    src/viewmodel/abitudiniviewmodel.h
    src/viewmodel/andamentoviewmodel.cpp
    src/viewmodel/andamentoviewmodel.h
    src/viewmodel/backupviewmodel.cpp
    src/viewmodel/backupviewmodel.h
    src/viewmodel/bloomviewmodel.cpp
    src/viewmodel/bloomviewmodel.h
    src/viewmodel/diarioviewmodel.cpp
    src/viewmodel/diarioviewmodel.h
    src/viewmodel/formatodata.h
    src/viewmodel/modelloabitudini.cpp
    src/viewmodel/modelloabitudini.h
    src/viewmodel/modellogiorni.cpp
    src/viewmodel/modellogiorni.h
    src/viewmodel/modellopagine.cpp
    src/viewmodel/modellopagine.h
    src/viewmodel/oggiviewmodel.cpp
    src/viewmodel/oggiviewmodel.h
    src/viewmodel/paginadiarioviewmodel.cpp
    src/viewmodel/paginadiarioviewmodel.h
    src/viewmodel/preferenzeviewmodel.cpp
    src/viewmodel/preferenzeviewmodel.h
)

# src/viewmodel serve al registro dei tipi QML generato, che include gli header per nome semplice.
target_include_directories(bloom PRIVATE src src/viewmodel)

set_source_files_properties(qml/Stile.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(bloom
    URI Bloom
    VERSION 1.0
    QML_FILES
        qml/BarraNavigazione.qml
        qml/CampoTesto.qml
        qml/CasellaGiorno.qml
        qml/Cerchio.qml
        qml/DialogoAbitudine.qml
        qml/DialogoAspetto.qml
        qml/DialogoBase.qml
        qml/DialogoGiorno.qml
        qml/DialogoStato.qml
        qml/DisegnoBloom.qml
        qml/EditorPagina.qml
        qml/EntrataLaterale.qml
        qml/EtichettaUmore.qml
        qml/FinestraErrore.qml
        qml/Icona.qml
        qml/IntestazionePagina.qml
        qml/Main.qml
        qml/Mese.qml
        qml/PaginaAbitudini.qml
        qml/PaginaAndamento.qml
        qml/PaginaCalendario.qml
        qml/PaginaDiario.qml
        qml/PaginaImpostazioni.qml
        qml/PaginaNovita.qml
        qml/PaginaOggi.qml
        qml/PaginaPassata.qml
        qml/PaginePassate.qml
        qml/Piantina.qml
        qml/Premibile.qml
        qml/PulsanteIcona.qml
        qml/PulsantePieno.qml
        qml/RigaAbitudine.qml
        qml/Riquadro.qml
        qml/SceltaUmore.qml
        qml/SegnoAbitudine.qml
        qml/Stile.qml
        qml/TestoSfumato.qml
    # Font incluso nell'app, con la sua licenza.
    RESOURCES
        font/Nunito.ttf
        font/OFL.txt
)

set_target_properties(bloom PROPERTIES
    WIN32_EXECUTABLE TRUE
    QT_ANDROID_APP_NAME "Bloom"
    # Non si cambia dopo la prima installazione (specifica, sezione 6).
    QT_ANDROID_PACKAGE_NAME "it.personale.bloom"
    QT_ANDROID_VERSION_NAME "${PROJECT_VERSION}"
    QT_ANDROID_VERSION_CODE ${BLOOM_CODICE_VERSIONE}
    QT_ANDROID_MIN_SDK_VERSION 28
    QT_ANDROID_TARGET_SDK_VERSION 36
    QT_ANDROID_APP_ICON "@mipmap/icona_bloom"
    QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

bloom_imposta_avvisi(bloom)
# La versione dell'app viene solo da project(... VERSION ...).
target_compile_definitions(bloom PRIVATE BLOOM_VERSIONE="${PROJECT_VERSION}")
if(MSVC)
    # C4702 (codice non eseguibile) nasce negli header di Qt dentro il C++ generato
    # da qmlcachegen per i file QML: non riguarda il codice scritto a mano.
    target_compile_options(bloom PRIVATE /wd4702)
endif()

# Icona su Windows; su Android la imposta QT_ANDROID_APP_ICON.
if(WIN32)
    target_sources(bloom PRIVATE src/bloom.rc)
endif()

target_link_libraries(bloom PRIVATE
    bloom_dati
    bloom_servizi
    Qt6::Quick
    Qt6::QuickControls2
)

include(GNUInstallDirs)
install(TARGETS bloom
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
