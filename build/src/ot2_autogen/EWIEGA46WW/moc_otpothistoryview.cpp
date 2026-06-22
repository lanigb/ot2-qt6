/****************************************************************************
** Meta object code from reading C++ file 'otpothistoryview.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../src/otpothistoryview.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'otpothistoryview.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN18OTPotHistoryBridgeE_t {};
} // unnamed namespace

template <> constexpr inline auto OTPotHistoryBridge::qt_create_metaobjectdata<qt_meta_tag_ZN18OTPotHistoryBridgeE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OTPotHistoryBridge",
        "picFullSizeRequested",
        "",
        "picId",
        "openTreeHistoryRequested",
        "treeId",
        "editPotRequested",
        "newPictureRequested",
        "picFullSize",
        "openTreeHistory",
        "editPot",
        "newPicture"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'picFullSizeRequested'
        QtMocHelpers::SignalData<void(int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'openTreeHistoryRequested'
        QtMocHelpers::SignalData<void(int)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Signal 'editPotRequested'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'newPictureRequested'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'picFullSize'
        QtMocHelpers::SlotData<void(int)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'openTreeHistory'
        QtMocHelpers::SlotData<void(int)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Slot 'editPot'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'newPicture'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OTPotHistoryBridge, qt_meta_tag_ZN18OTPotHistoryBridgeE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OTPotHistoryBridge::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18OTPotHistoryBridgeE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18OTPotHistoryBridgeE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN18OTPotHistoryBridgeE_t>.metaTypes,
    nullptr
} };

void OTPotHistoryBridge::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OTPotHistoryBridge *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->picFullSizeRequested((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->openTreeHistoryRequested((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->editPotRequested(); break;
        case 3: _t->newPictureRequested(); break;
        case 4: _t->picFullSize((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->openTreeHistory((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->editPot(); break;
        case 7: _t->newPicture(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (OTPotHistoryBridge::*)(int )>(_a, &OTPotHistoryBridge::picFullSizeRequested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (OTPotHistoryBridge::*)(int )>(_a, &OTPotHistoryBridge::openTreeHistoryRequested, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (OTPotHistoryBridge::*)()>(_a, &OTPotHistoryBridge::editPotRequested, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (OTPotHistoryBridge::*)()>(_a, &OTPotHistoryBridge::newPictureRequested, 3))
            return;
    }
}

const QMetaObject *OTPotHistoryBridge::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OTPotHistoryBridge::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18OTPotHistoryBridgeE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int OTPotHistoryBridge::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void OTPotHistoryBridge::picFullSizeRequested(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void OTPotHistoryBridge::openTreeHistoryRequested(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void OTPotHistoryBridge::editPotRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void OTPotHistoryBridge::newPictureRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
namespace {
struct qt_meta_tag_ZN16OTPotHistoryViewE_t {};
} // unnamed namespace

template <> constexpr inline auto OTPotHistoryView::qt_create_metaobjectdata<qt_meta_tag_ZN16OTPotHistoryViewE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OTPotHistoryView",
        "picFullSizeNewTabSig",
        "",
        "picId",
        "treeHistoryNewTabSig",
        "treeId",
        "loadPage",
        "dbChangedSlot",
        "status",
        "onPicFullSize",
        "onOpenTreeHistory",
        "onEditPot",
        "onNewPicture"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'picFullSizeNewTabSig'
        QtMocHelpers::SignalData<void(int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'treeHistoryNewTabSig'
        QtMocHelpers::SignalData<void(int)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Slot 'loadPage'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'dbChangedSlot'
        QtMocHelpers::SlotData<void(bool)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'onPicFullSize'
        QtMocHelpers::SlotData<void(int)>(9, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'onOpenTreeHistory'
        QtMocHelpers::SlotData<void(int)>(10, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Slot 'onEditPot'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onNewPicture'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OTPotHistoryView, qt_meta_tag_ZN16OTPotHistoryViewE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OTPotHistoryView::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16OTPotHistoryViewE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16OTPotHistoryViewE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16OTPotHistoryViewE_t>.metaTypes,
    nullptr
} };

void OTPotHistoryView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OTPotHistoryView *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->picFullSizeNewTabSig((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->treeHistoryNewTabSig((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->loadPage(); break;
        case 3: _t->dbChangedSlot((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->onPicFullSize((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->onOpenTreeHistory((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->onEditPot(); break;
        case 7: _t->onNewPicture(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (OTPotHistoryView::*)(int )>(_a, &OTPotHistoryView::picFullSizeNewTabSig, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (OTPotHistoryView::*)(int )>(_a, &OTPotHistoryView::treeHistoryNewTabSig, 1))
            return;
    }
}

const QMetaObject *OTPotHistoryView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OTPotHistoryView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16OTPotHistoryViewE_t>.strings))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int OTPotHistoryView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void OTPotHistoryView::picFullSizeNewTabSig(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void OTPotHistoryView::treeHistoryNewTabSig(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}
QT_WARNING_POP
