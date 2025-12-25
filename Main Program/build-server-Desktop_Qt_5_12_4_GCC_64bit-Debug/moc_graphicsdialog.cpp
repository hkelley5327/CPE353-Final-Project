/****************************************************************************
** Meta object code from reading C++ file 'graphicsdialog.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../server/graphicsdialog.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'graphicsdialog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_GraphicsDialog_t {
    QByteArrayData data[16];
    char stringdata0[187];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_GraphicsDialog_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_GraphicsDialog_t qt_meta_stringdata_GraphicsDialog = {
    {
QT_MOC_LITERAL(0, 0, 14), // "GraphicsDialog"
QT_MOC_LITERAL(1, 15, 14), // "inputGenerated"
QT_MOC_LITERAL(2, 30, 0), // ""
QT_MOC_LITERAL(3, 31, 5), // "input"
QT_MOC_LITERAL(4, 37, 12), // "stateUpdated"
QT_MOC_LITERAL(5, 50, 5), // "state"
QT_MOC_LITERAL(6, 56, 12), // "gameFinished"
QT_MOC_LITERAL(7, 69, 19), // "receiveNetworkInput"
QT_MOC_LITERAL(8, 89, 16), // "addNetworkPlayer"
QT_MOC_LITERAL(9, 106, 8), // "clientId"
QT_MOC_LITERAL(10, 115, 8), // "username"
QT_MOC_LITERAL(11, 124, 5), // "color"
QT_MOC_LITERAL(12, 130, 19), // "removeNetworkPlayer"
QT_MOC_LITERAL(13, 150, 14), // "movementUpdate"
QT_MOC_LITERAL(14, 165, 10), // "boundaries"
QT_MOC_LITERAL(15, 176, 10) // "enemyShoot"

    },
    "GraphicsDialog\0inputGenerated\0\0input\0"
    "stateUpdated\0state\0gameFinished\0"
    "receiveNetworkInput\0addNetworkPlayer\0"
    "clientId\0username\0color\0removeNetworkPlayer\0"
    "movementUpdate\0boundaries\0enemyShoot"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_GraphicsDialog[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   59,    2, 0x06 /* Public */,
       4,    1,   62,    2, 0x06 /* Public */,
       6,    0,   65,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       7,    1,   66,    2, 0x0a /* Public */,
       8,    3,   69,    2, 0x0a /* Public */,
      12,    1,   76,    2, 0x0a /* Public */,
      13,    0,   79,    2, 0x08 /* Private */,
      14,    0,   80,    2, 0x08 /* Private */,
      15,    0,   81,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QJsonObject,    3,
    QMetaType::Void, QMetaType::QJsonObject,    5,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QJsonObject,    3,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString,    9,   10,   11,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void GraphicsDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<GraphicsDialog *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->inputGenerated((*reinterpret_cast< const QJsonObject(*)>(_a[1]))); break;
        case 1: _t->stateUpdated((*reinterpret_cast< const QJsonObject(*)>(_a[1]))); break;
        case 2: _t->gameFinished(); break;
        case 3: _t->receiveNetworkInput((*reinterpret_cast< const QJsonObject(*)>(_a[1]))); break;
        case 4: _t->addNetworkPlayer((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 5: _t->removeNetworkPlayer((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->movementUpdate(); break;
        case 7: _t->boundaries(); break;
        case 8: _t->enemyShoot(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (GraphicsDialog::*)(const QJsonObject & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&GraphicsDialog::inputGenerated)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (GraphicsDialog::*)(const QJsonObject & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&GraphicsDialog::stateUpdated)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (GraphicsDialog::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&GraphicsDialog::gameFinished)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject GraphicsDialog::staticMetaObject = { {
    &QDialog::staticMetaObject,
    qt_meta_stringdata_GraphicsDialog.data,
    qt_meta_data_GraphicsDialog,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *GraphicsDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GraphicsDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_GraphicsDialog.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int GraphicsDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void GraphicsDialog::inputGenerated(const QJsonObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void GraphicsDialog::stateUpdated(const QJsonObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void GraphicsDialog::gameFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
