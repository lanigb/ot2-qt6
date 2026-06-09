# Migration Qt4 → Qt6 — OT2 v1.1

## Ce qui a été modifié

### Système de build
- `src.pro` / `ot2.pro` (qmake) **remplacés** par `CMakeLists.txt` (CMake 3.16+)
- `CMAKE_AUTOMOC`, `CMAKE_AUTOUIC`, `CMAKE_AUTORCC` activés
- Module `Qt6::Xml` ajouté (séparé de `QtCore` en Qt5/6)
- MySQL client détecté optionnellement sur Linux

### API supprimées / renommées

| Qt4 | Qt6 | Fichiers concernés |
|-----|-----|--------------------|
| `str.toAscii()` | `str.toLatin1()` | 265 occurrences, tous les `.cpp` |
| `QString::null` | `QString()` | `otapplication.h`, `otlistview.cpp`, `otindexedlistitem.h` |
| `QMessageBox::NoButton` | supprimé (signature à 2 boutons) | 115 occurrences |
| `QApplication::UnicodeUTF8` | supprimé | `ui_dbprefpane.h` |
| `qWarning(QString)` | `qWarning() << str` | tous les `.cpp` |
| `#include <QtGui/QXxx>` | `#include <QtWidgets/QXxx>` | `ui_dbprefpane.h` |
| `QApplication::translate("ctx","str",0,encoding)` | `tr("str")` | `ui_dbprefpane.h` |
| `macEventFilter(EventHandlerCallRef, EventRef)` | supprimé (Carbon/Mac) | `otapplication.h/.cpp` |
| `#include <Carbon/Carbon.h>` | supprimé | `otapplication.cpp` |

### Connexions signal/slot (ancienne syntaxe)

Les ~280 `connect(obj, SIGNAL(foo()), obj, SLOT(bar()))` sont **conservées** :
elles compilent et fonctionnent en Qt6 (compatibilité maintenue).

Migration recommandée vers la nouvelle syntaxe :
```cpp
// Qt4 (fonctionne encore en Qt6)
connect(btn, SIGNAL(clicked()), this, SLOT(mySlot()));

// Qt6 moderne (préférable)
connect(btn, &QPushButton::clicked, this, &MyClass::mySlot);
```

### Ce qui n'a PAS changé

- Toute la logique métier / SQL / XML
- Les fichiers `.ui` (Designer) : compatibles sans modification
- Les fichiers `.qrc` : compatibles sans modification
- Les fichiers `.ts` (traductions) : compatibles sans modification
- La structure des classes

## Build

### Linux
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

### Windows (MSVC ou MinGW)
```bat
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.x.x/msvc2019_64
cmake --build . --config Release
```

### Prérequis
- Qt 6.2+ (testé avec 6.4+)
- CMake 3.16+
- Compilateur C++17

## Compilation Qt6 — points d'attention résiduels

1. **`ui_dbprefpane.h`** est un fichier généré par Qt4's `uic` présent dans les
   sources. En Qt6, il sera **regénéré automatiquement** par AUTOUIC à partir de
   `dbprefpane.ui`. Le fichier existant peut être supprimé.

2. **`qrc_ot2.cpp`** et **`moc_*.cpp`** : idem, générés. CMake + AUTORCC/AUTOMOC
   les regénèrent. Les versions présentes dans les sources peuvent être ignorées.

3. **MySQL** : le driver Qt `QMYSQL` doit être disponible dans votre installation
   Qt6. Sur Linux, `libmysqlclient` doit être installé.
