/****************************************************************************
** Meta object code from reading C++ file 'otmainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../otmainwindow.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'otmainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN12OTMainWindowE_t {};
} // unnamed namespace

template <> constexpr inline auto OTMainWindow::qt_create_metaobjectdata<qt_meta_tag_ZN12OTMainWindowE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OTMainWindow",
        "slotFileQuit",
        "",
        "slotFilePrint",
        "slotExportToHtml",
        "slotMainPref",
        "launchConfigWizard",
        "slotManageThumbnails",
        "exportToRemovableMediaSlot",
        "importFromRemovableMediaSlot",
        "slotSeeAbout",
        "slotSeeManual",
        "treeHistoryNewTab",
        "recordId",
        "potHistoryNewTab",
        "picFullSizeNewTab",
        "eventDisplayViewNewTab",
        "slotAddSpecies",
        "slotManageTreeTypes",
        "slotManagePhotoTypes",
        "slotManageEventTypes",
        "slotManagePotShapes",
        "slotManageTreeStyles",
        "closeCurrentTab",
        "closeView",
        "QWidget*",
        "w",
        "newTreeSlot",
        "newPictureSlot",
        "newEventSlot",
        "newPotSlot",
        "runWizardSlot",
        "fileMenuShowSlot",
        "leftTabChangedSlot",
        "rightTabChangedSlot",
        "setCurrentTabName",
        "newName",
        "newSheetSlot",
        "openSheetSlot",
        "sheetId",
        "setSheetMap",
        "OTSheetWidget*",
        "potViewUpdateAfterPicUpdate",
        "treeId"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'slotFileQuit'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotFilePrint'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotExportToHtml'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotMainPref'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'launchConfigWizard'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotManageThumbnails'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'exportToRemovableMediaSlot'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'importFromRemovableMediaSlot'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotSeeAbout'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotSeeManual'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'treeHistoryNewTab'
        QtMocHelpers::SlotData<void(int)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 13 },
        }}),
        // Slot 'potHistoryNewTab'
        QtMocHelpers::SlotData<void(int)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 13 },
        }}),
        // Slot 'picFullSizeNewTab'
        QtMocHelpers::SlotData<void(int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 13 },
        }}),
        // Slot 'eventDisplayViewNewTab'
        QtMocHelpers::SlotData<void(int)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 13 },
        }}),
        // Slot 'slotAddSpecies'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotManageTreeTypes'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotManagePhotoTypes'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotManageEventTypes'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotManagePotShapes'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'slotManageTreeStyles'
        QtMocHelpers::SlotData<void()>(22, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'closeCurrentTab'
        QtMocHelpers::SlotData<void(bool)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 2 },
        }}),
        // Slot 'closeCurrentTab'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'closeView'
        QtMocHelpers::SlotData<void(QWidget *)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 25, 26 },
        }}),
        // Slot 'newTreeSlot'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'newPictureSlot'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'newEventSlot'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'newPotSlot'
        QtMocHelpers::SlotData<void()>(30, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'runWizardSlot'
        QtMocHelpers::SlotData<void()>(31, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'fileMenuShowSlot'
        QtMocHelpers::SlotData<void()>(32, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'leftTabChangedSlot'
        QtMocHelpers::SlotData<void(int)>(33, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 2 },
        }}),
        // Slot 'rightTabChangedSlot'
        QtMocHelpers::SlotData<void(int)>(34, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 2 },
        }}),
        // Slot 'setCurrentTabName'
        QtMocHelpers::SlotData<void(QString)>(35, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 36 },
        }}),
        // Slot 'newSheetSlot'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'openSheetSlot'
        QtMocHelpers::SlotData<void(int)>(38, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 39 },
        }}),
        // Slot 'setSheetMap'
        QtMocHelpers::SlotData<void(int, OTSheetWidget *)>(40, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 39 }, { 0x80000000 | 41, 26 },
        }}),
        // Slot 'potViewUpdateAfterPicUpdate'
        QtMocHelpers::SlotData<void(int)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 43 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OTMainWindow, qt_meta_tag_ZN12OTMainWindowE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OTMainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12OTMainWindowE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12OTMainWindowE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12OTMainWindowE_t>.metaTypes,
    nullptr
} };

void OTMainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OTMainWindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->slotFileQuit(); break;
        case 1: _t->slotFilePrint(); break;
        case 2: _t->slotExportToHtml(); break;
        case 3: _t->slotMainPref(); break;
        case 4: _t->launchConfigWizard(); break;
        case 5: _t->slotManageThumbnails(); break;
        case 6: _t->exportToRemovableMediaSlot(); break;
        case 7: _t->importFromRemovableMediaSlot(); break;
        case 8: _t->slotSeeAbout(); break;
        case 9: _t->slotSeeManual(); break;
        case 10: _t->treeHistoryNewTab((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->potHistoryNewTab((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 12: _t->picFullSizeNewTab((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->eventDisplayViewNewTab((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 14: _t->slotAddSpecies(); break;
        case 15: _t->slotManageTreeTypes(); break;
        case 16: _t->slotManagePhotoTypes(); break;
        case 17: _t->slotManageEventTypes(); break;
        case 18: _t->slotManagePotShapes(); break;
        case 19: _t->slotManageTreeStyles(); break;
        case 20: _t->closeCurrentTab((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: _t->closeCurrentTab(); break;
        case 22: _t->closeView((*reinterpret_cast<std::add_pointer_t<QWidget*>>(_a[1]))); break;
        case 23: _t->newTreeSlot(); break;
        case 24: _t->newPictureSlot(); break;
        case 25: _t->newEventSlot(); break;
        case 26: _t->newPotSlot(); break;
        case 27: _t->runWizardSlot(); break;
        case 28: _t->fileMenuShowSlot(); break;
        case 29: _t->leftTabChangedSlot((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 30: _t->rightTabChangedSlot((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 31: _t->setCurrentTabName((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 32: _t->newSheetSlot(); break;
        case 33: _t->openSheetSlot((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 34: _t->setSheetMap((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<OTSheetWidget*>>(_a[2]))); break;
        case 35: _t->potViewUpdateAfterPicUpdate((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 22:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QWidget* >(); break;
            }
            break;
        }
    }
}

const QMetaObject *OTMainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OTMainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12OTMainWindowE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int OTMainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 36)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 36;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 36)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 36;
    }
    return _id;
}
QT_WARNING_POP
