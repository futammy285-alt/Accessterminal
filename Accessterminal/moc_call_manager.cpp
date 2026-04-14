/****************************************************************************
** Meta object code from reading C++ file 'call_manager.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "modules/call_manager/call_manager.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'call_manager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CallManager_t {
    QByteArrayData data[17];
    char stringdata0[178];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CallManager_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CallManager_t qt_meta_stringdata_CallManager = {
    {
QT_MOC_LITERAL(0, 0, 11), // "CallManager"
QT_MOC_LITERAL(1, 12, 12), // "stateChanged"
QT_MOC_LITERAL(2, 25, 0), // ""
QT_MOC_LITERAL(3, 26, 9), // "CallState"
QT_MOC_LITERAL(4, 36, 5), // "state"
QT_MOC_LITERAL(5, 42, 11), // "callStarted"
QT_MOC_LITERAL(6, 54, 6), // "number"
QT_MOC_LITERAL(7, 61, 13), // "callConnected"
QT_MOC_LITERAL(8, 75, 9), // "callEnded"
QT_MOC_LITERAL(9, 85, 8), // "duration"
QT_MOC_LITERAL(10, 94, 10), // "callFailed"
QT_MOC_LITERAL(11, 105, 6), // "reason"
QT_MOC_LITERAL(12, 112, 12), // "incomingCall"
QT_MOC_LITERAL(13, 125, 15), // "durationUpdated"
QT_MOC_LITERAL(14, 141, 7), // "seconds"
QT_MOC_LITERAL(15, 149, 15), // "onDurationTimer"
QT_MOC_LITERAL(16, 165, 12) // "onAutoHangup"

    },
    "CallManager\0stateChanged\0\0CallState\0"
    "state\0callStarted\0number\0callConnected\0"
    "callEnded\0duration\0callFailed\0reason\0"
    "incomingCall\0durationUpdated\0seconds\0"
    "onDurationTimer\0onAutoHangup"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CallManager[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   59,    2, 0x06 /* Public */,
       5,    1,   62,    2, 0x06 /* Public */,
       7,    0,   65,    2, 0x06 /* Public */,
       8,    1,   66,    2, 0x06 /* Public */,
      10,    1,   69,    2, 0x06 /* Public */,
      12,    1,   72,    2, 0x06 /* Public */,
      13,    1,   75,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      15,    0,   78,    2, 0x08 /* Private */,
      16,    0,   79,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, QMetaType::Int,   14,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CallManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CallManager *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->stateChanged((*reinterpret_cast< CallState(*)>(_a[1]))); break;
        case 1: _t->callStarted((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->callConnected(); break;
        case 3: _t->callEnded((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->callFailed((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: _t->incomingCall((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 6: _t->durationUpdated((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->onDurationTimer(); break;
        case 8: _t->onAutoHangup(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CallManager::*)(CallState );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::stateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CallManager::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::callStarted)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CallManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::callConnected)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CallManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::callEnded)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (CallManager::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::callFailed)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (CallManager::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::incomingCall)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (CallManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CallManager::durationUpdated)) {
                *result = 6;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CallManager::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_CallManager.data,
    qt_meta_data_CallManager,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CallManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CallManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CallManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CallManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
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
void CallManager::stateChanged(CallState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CallManager::callStarted(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void CallManager::callConnected()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void CallManager::callEnded(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void CallManager::callFailed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void CallManager::incomingCall(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void CallManager::durationUpdated(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
