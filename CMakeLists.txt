cmake_minimum_required(VERSION 3.25)

project(Bloom
    VERSION 0.1.0
    DESCRIPTION "App personale per abitudini quotidiane e diario"
    LANGUAGES CXX)

# Codice versione di Android ricavato dalla versione: 0.1.0 -> 100, 1.2.3 -> 10203.
# Cresce da solo a ogni rilascio, purché MINOR e PATCH restino sotto 100.
math(EXPR BLOOM_CODICE_VERSIONE
    "${PROJECT_VERSION_MAJOR} * 10000 + ${PROJECT_VERSION_MINOR} * 100 + ${PROJECT_VERSION_PATCH}")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.12 REQUIRED COMPONENTS Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.12)

# Avvisi del compilatore per tutti i target del progetto.
function(bloom_imposta_avvisi target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

qt_add_executable(bloom
    src/main.cpp
)

set_source_files_properties(qml/Stile.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(bloom
    URI Bloom
    VERSION 1.0
    QML_FILES
        qml/BarraNavigazione.qml
        qml/Icona.qml
        qml/Main.qml
        qml/PaginaAndamento.qml
        qml/PaginaDiario.qml
        qml/PaginaOggi.qml
        qml/PaginaSezione.qml
        qml/Stile.qml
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
    Qt6::Quick
    Qt6::QuickControls2
)

include(GNUInstallDirs)
install(TARGETS bloom
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
