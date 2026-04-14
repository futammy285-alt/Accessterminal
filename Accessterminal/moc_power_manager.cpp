/****************************************************************************
** Meta object code from reading C++ file 'power_manager.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "modules/power_manager/power_manager.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'power_manager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_PowerManager_t {
    QByteArrayData data[17];
    char stringdata0[202];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PowerManager_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PowerManager_t qt_meta_stringdata_PowerManager = {
    {
QT_MOC_LITERAL(0, 0, 12), // "PowerManager"
QT_MOC_LITERAL(1, 13, 12), // "stateChanged"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 10), // "PowerState"
QT_MOC_LITERAL(4, 38, 5), // "state"
QT_MOC_LITERAL(5, 44, 9), // "poweredOn"
QT_MOC_LITERAL(6, 54, 10), // "poweredOff"
QT_MOC_LITERAL(7, 65, 12), // "goingToSleep"
QT_MOC_LITERAL(8, 78, 6), // "wokeUp"
QT_MOC_LITERAL(9, 85, 19), // "batteryLevelChanged"
QT_MOC_LITERAL(10, 105, 5), // "level"
QT_MOC_LITERAL(11, 111, 14), // "powerConnected"
QT_MOC_LITERAL(12, 126, 9), // "connected"
QT_MOC_LITERAL(13, 136, 16), // "autoSleepWarning"
QT_MOC_LITERAL(14, 153, 16), // "secondsRemaining"
QT_MOC_LITERAL(15, 170, 16), // "onAutoSleepTimer"
QT_MOC_LITERAL(16, 187, 14) // "onBatteryTimer"

    },
    "PowerManager\0stateChanged\0\0PowerState\0"
    "state\0poweredOn\0poweredOff\0goingToSleep\0"
    "wokeUp\0batteryLevelChanged\0level\0"
    "powerConnected\0connected\0autoSleepWarning\0"
    "secondsRemaining\0onAutoSleepTimer\0"
    "onBatteryTimer"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PowerManager[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       8,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   64,    2, 0x06 /* Public */,
       5,    0,   67,    2, 0x06 /* Public */,
       6,    0,   68,    2, 0x06 /* Public */,
       7,    0,   69,    2, 0x06 /* Public */,
       8,    0,   70,    2, 0x06 /* Public */,
       9,    1,   71,    2, 0x06 /* Public */,
      11,    1,   74,    2, 0x06 /* Public */,
      13,    1,   77,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      15,    0,   80,    2, 0x08 /* Private */,
      16,    0,   81,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Bool,   12,
    QMetaType::Void, QMetaType::Int,   14,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void PowerManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PowerManager *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->stateChanged((*reinterpret_cast< PowerState(*)>(_a[1]))); break;
        case 1: _t->poweredOn(); break;
        case 2: _t->poweredOff(); break;
        case 3: _t->goingToSleep(); break;
        case 4: _t->wokeUp(); break;
        case 5: _t->batteryLevelChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->powerConnected((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 7: _t->autoSleepWarning((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->onAutoSleepTimer(); break;
        case 9: _t->onBatteryTimer(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (PowerManager::*)(PowerState );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::stateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::poweredOn)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::poweredOff)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::goingToSleep)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::wokeUp)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::batteryLevelChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::powerConnected)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (PowerManager::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PowerManager::autoSleepWarning)) {
                *result = 7;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject PowerManager::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_PowerManager.data,
    qt_meta_data_PowerManager,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *PowerManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PowerManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_PowerManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int PowerManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void PowerManager::stateChanged(PowerState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void PowerManager::poweredOn()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void PowerManager::poweredOff()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void PowerManager::goingToSleep()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void PowerManager::wokeUp()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void PowerManager::batteryLevelChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void PowerManager::powerConnected(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void PowerManager::autoSleepWarning(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
