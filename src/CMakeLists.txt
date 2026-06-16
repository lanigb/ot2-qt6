# ── Sources ──────────────────────────────────────────────────────────────────
set(OT2_SOURCES
    ot2.cpp
    otmainwindow.cpp
    otutils.cpp
    otdbprefpane.cpp
    otapplication.cpp
    otprefwizard.cpp
    otpathprefpane.cpp
    otnavwidget.cpp
    otprefdlg.cpp
    otlistviewitem.cpp
    ottreesummary.cpp
    othtmllistview.cpp
    otimageprovider.cpp
    otsimplenavwidget.cpp
    ottreeview.cpp
    otnewtreedlg.cpp
    otnewpicdlg.cpp
    otneweventdlg.cpp
    otindexedlistitem.cpp
    oteventsummary.cpp
    otpixlabelnodistort.cpp
    otpicsummary.cpp
    otpicview.cpp
    otpotsummary.cpp
    oteventview.cpp
    otpotview.cpp
    otnewpotdlg.cpp
    ottreehistorytopwidget.cpp
    ottreehistoryview.cpp
    otabstractnavwidget.cpp
    otlinenavwidget.cpp
    otpicdisplay.cpp
    oteventdisplay.cpp
    otpothistoryview.cpp
    otpotevent.cpp
    otpothistorytopwidget.cpp
    otfullsizepicview.cpp
    otscalepicwidget.cpp
    otnewspeciesdlg.cpp
    otsetupwidget.cpp
    othomewidget.cpp
    otmanual.cpp
    otabout.cpp
    ottreehistorybotttomwidget.cpp
    ottableview.cpp
    otchoosedefaultpic.cpp
    othtmlexportdlg.cpp
    otmiscprefpane.cpp
    otabstracttableview.cpp
    otcheckbox.cpp
    oteventtable.cpp
    ottreetable.cpp
    otpicturetable.cpp
    otnewpicbox.cpp
    otpicturelistwidget.cpp
    oteditpicdlg.cpp
    otpottable.cpp
    otstyletable.cpp
    otsheetwidget.cpp
    otsheetlist.cpp
    otindexedaction.cpp
    otresizerobject.cpp
    otresizingthread.cpp
    otloadimagethread.cpp
    otpicupdateevent.cpp
    otupdatepothistoryevent.cpp
    otupdatetreehistoryevent.cpp
    oteventnavwidget.cpp
    ottreeevent.cpp
    otpothevent.cpp
    oteventdisplayview.cpp
    otexportcollectionwizard.cpp
    otecwizardpage1.cpp
    otecwizardpage2.cpp
    otimportcollectionwizard.cpp
    oticwizardpage1.cpp
    oticwizardpage2.cpp
    otresizingwizard.cpp
    otresizingpref.cpp
)

# ── Fichiers UI (.ui → AUTOUIC les traitera automatiquement) ─────────────────
set(OT2_UI_FILES
    dbprefpane.ui
    prefwizard.ui
    navwidget.ui
    mainwindow.ui
    newtreedlg.ui
    newpicdlgtemp.ui
    neweventdlg.ui
    newpotdlg.ui
    linenavwidget.ui
    editpicdlgtemp.ui
    eventnavwidget.ui
)

# ── Ressources ────────────────────────────────────────────────────────────────
set(OT2_RESOURCES
    ot2.qrc
)

# ── Cible exécutable ──────────────────────────────────────────────────────────
qt_add_executable(ot2
    ${OT2_SOURCES}
    ${OT2_UI_FILES}
    ${OT2_RESOURCES}
)

# ── Includes ──────────────────────────────────────────────────────────────────
target_include_directories(ot2 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}   # pour les ui_*.h générés par AUTOUIC
)

# ── Liens Qt6 ─────────────────────────────────────────────────────────────────
target_link_libraries(ot2 PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Xml
    Qt6::WebEngineWidgets
    Qt6::WebChannel
)

# ── MySQL (Linux uniquement, optionnel) ───────────────────────────────────────
if(UNIX AND NOT APPLE)
    find_library(MYSQLCLIENT_LIB mysqlclient)
    if(MYSQLCLIENT_LIB)
        target_link_libraries(ot2 PRIVATE ${MYSQLCLIENT_LIB})
        message(STATUS "MySQL client found: ${MYSQLCLIENT_LIB}")
    else()
        message(STATUS "MySQL client not found — SQLite only build")
    endif()
endif()

# ── Propriétés Windows (sous-système GUI, pas de console) ────────────────────
if(WIN32)
    set_target_properties(ot2 PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# ── Propriétés macOS (bundle) ─────────────────────────────────────────────────
if(APPLE)
    set_target_properties(ot2 PROPERTIES
        MACOSX_BUNDLE TRUE
    )
endif()

# ── Installation ──────────────────────────────────────────────────────────────
install(TARGETS ot2
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION bin
)
