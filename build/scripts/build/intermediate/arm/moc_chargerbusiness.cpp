/****************************************************************************
** Meta object code from reading C++ file 'chargerbusiness.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../src/business/chargerbusiness.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'chargerbusiness.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ChargerBusiness_t {
    QByteArrayData data[13];
    char stringdata0[150];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ChargerBusiness_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ChargerBusiness_t qt_meta_stringdata_ChargerBusiness = {
    {
QT_MOC_LITERAL(0, 0, 15), // "ChargerBusiness"
QT_MOC_LITERAL(1, 16, 11), // "onConnected"
QT_MOC_LITERAL(2, 28, 0), // ""
QT_MOC_LITERAL(3, 29, 14), // "onDisconnected"
QT_MOC_LITERAL(4, 44, 16), // "onStatusReceived"
QT_MOC_LITERAL(5, 61, 13), // "StatusMessage"
QT_MOC_LITERAL(6, 75, 6), // "status"
QT_MOC_LITERAL(7, 82, 15), // "onErrorOccurred"
QT_MOC_LITERAL(8, 98, 8), // "errorMsg"
QT_MOC_LITERAL(9, 107, 20), // "onOperationRequested"
QT_MOC_LITERAL(10, 128, 9), // "operation"
QT_MOC_LITERAL(11, 138, 5), // "gunId"
QT_MOC_LITERAL(12, 144, 5) // "param"

    },
    "ChargerBusiness\0onConnected\0\0"
    "onDisconnected\0onStatusReceived\0"
    "StatusMessage\0status\0onErrorOccurred\0"
    "errorMsg\0onOperationRequested\0operation\0"
    "gunId\0param"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ChargerBusiness[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x08 /* Private */,
       3,    0,   40,    2, 0x08 /* Private */,
       4,    1,   41,    2, 0x08 /* Private */,
       7,    1,   44,    2, 0x08 /* Private */,
       9,    3,   47,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void, QMetaType::QString, QMetaType::Int, QMetaType::QString,   10,   11,   12,

       0        // eod
};

void ChargerBusiness::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ChargerBusiness *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onConnected(); break;
        case 1: _t->onDisconnected(); break;
        case 2: _t->onStatusReceived((*reinterpret_cast< const StatusMessage(*)>(_a[1]))); break;
        case 3: _t->onErrorOccurred((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: _t->onOperationRequested((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject ChargerBusiness::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_ChargerBusiness.data,
    qt_meta_data_ChargerBusiness,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ChargerBusiness::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ChargerBusiness::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ChargerBusiness.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ChargerBusiness::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
