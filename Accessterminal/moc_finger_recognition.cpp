/****************************************************************************
** Meta object code from reading C++ file 'finger_recognition.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "modules/finger_recognition/finger_recognition.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'finger_recognition.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_FingerRecognition_t {
    QByteArrayData data[20];
    char stringdata0[232];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_FingerRecognition_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_FingerRecognition_t qt_meta_stringdata_FingerRecognition = {
    {
QT_MOC_LITERAL(0, 0, 17), // "FingerRecognition"
QT_MOC_LITERAL(1, 18, 14), // "fingerDetected"
QT_MOC_LITERAL(2, 33, 0), // ""
QT_MOC_LITERAL(3, 34, 13), // "fingerRemoved"
QT_MOC_LITERAL(4, 48, 18), // "recognitionSuccess"
QT_MOC_LITERAL(5, 67, 6), // "userId"
QT_MOC_LITERAL(6, 74, 8), // "userName"
QT_MOC_LITERAL(7, 83, 5), // "score"
QT_MOC_LITERAL(8, 89, 17), // "recognitionFailed"
QT_MOC_LITERAL(9, 107, 20), // "registrationProgress"
QT_MOC_LITERAL(10, 128, 4), // "step"
QT_MOC_LITERAL(11, 133, 5), // "total"
QT_MOC_LITERAL(12, 139, 7), // "message"
QT_MOC_LITERAL(13, 147, 21), // "registrationCompleted"
QT_MOC_LITERAL(14, 169, 7), // "success"
QT_MOC_LITERAL(15, 177, 12), // "stateChanged"
QT_MOC_LITERAL(16, 190, 16), // "RecognitionState"
QT_MOC_LITERAL(17, 207, 5), // "state"
QT_MOC_LITERAL(18, 213, 5), // "error"
QT_MOC_LITERAL(19, 219, 12) // "onPollFinger"

    },
    "FingerRecognition\0fingerDetected\0\0"
    "fingerRemoved\0recognitionSuccess\0"
    "userId\0userName\0score\0recognitionFailed\0"
    "registrationProgress\0step\0total\0message\0"
    "registrationCompleted\0success\0"
    "stateChanged\0RecognitionState\0state\0"
    "error\0onPollFinger"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_FingerRecognition[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       8,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x06 /* Public */,
       3,    0,   60,    2, 0x06 /* Public */,
       4,    3,   61,    2, 0x06 /* Public */,
       8,    0,   68,    2, 0x06 /* Public */,
       9,    3,   69,    2, 0x06 /* Public */,
      13,    3,   76,    2, 0x06 /* Public */,
      15,    1,   83,    2, 0x06 /* Public */,
      18,    1,   86,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      19,    0,   89,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Int,    5,    6,    7,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::QString,   10,   11,   12,
    QMetaType::Void, QMetaType::Bool, QMetaType::Int, QMetaType::QString,   14,    5,   12,
    QMetaType::Void, 0x80000000 | 16,   17,
    QMetaType::Void, QMetaType::QString,   12,

 // slots: parameters
    QMetaType::Void,

       0        // eod
};

void FingerRecognition::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<FingerRecognition *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->fingerDetected(); break;
        case 1: _t->fingerRemoved(); break;
        case 2: _t->recognitionSuccess((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 3: _t->recognitionFailed(); break;
        case 4: _t->registrationProgress((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 5: _t->registrationCompleted((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 6: _t->stateChanged((*reinterpret_cast< RecognitionState(*)>(_a[1]))); break;
        case 7: _t->error((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 8: _t->onPollFinger(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (FingerRecognition::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::fingerDetected)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::fingerRemoved)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)(int , const QString & , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::recognitionSuccess)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::recognitionFailed)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)(int , int , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::registrationProgress)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)(bool , int , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::registrationCompleted)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)(RecognitionState );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::stateChanged)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (FingerRecognition::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FingerRecognition::error)) {
                *result = 7;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject FingerRecognition::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_FingerRecognition.data,
    qt_meta_data_FingerRecognition,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *FingerRecognition::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FingerRecognition::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_FingerRecognition.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int FingerRecognition::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void FingerRecognition::fingerDetected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void FingerRecognition::fingerRemoved()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void FingerRecognition::recognitionSuccess(int _t1, const QString & _t2, int _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void FingerRecognition::recognitionFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void FingerRecognition::registrationProgress(int _t1, int _t2, const QString & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void FingerRecognition::registrationCompleted(bool _t1, int _t2, const QString & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void FingerRecognition::stateChanged(RecognitionState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void FingerRecognition::error(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
