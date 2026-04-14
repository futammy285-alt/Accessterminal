/****************************************************************************
** Meta object code from reading C++ file 'face_recognition.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "modules/face_recognition/face_recognition.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'face_recognition.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_FaceRecognition_t {
    QByteArrayData data[17];
    char stringdata0[198];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_FaceRecognition_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_FaceRecognition_t qt_meta_stringdata_FaceRecognition = {
    {
QT_MOC_LITERAL(0, 0, 15), // "FaceRecognition"
QT_MOC_LITERAL(1, 16, 12), // "faceDetected"
QT_MOC_LITERAL(2, 29, 0), // ""
QT_MOC_LITERAL(3, 30, 8), // "faceRect"
QT_MOC_LITERAL(4, 39, 18), // "recognitionSuccess"
QT_MOC_LITERAL(5, 58, 6), // "userId"
QT_MOC_LITERAL(6, 65, 8), // "userName"
QT_MOC_LITERAL(7, 74, 10), // "confidence"
QT_MOC_LITERAL(8, 85, 17), // "recognitionFailed"
QT_MOC_LITERAL(9, 103, 21), // "registrationCompleted"
QT_MOC_LITERAL(10, 125, 7), // "success"
QT_MOC_LITERAL(11, 133, 7), // "message"
QT_MOC_LITERAL(12, 141, 12), // "stateChanged"
QT_MOC_LITERAL(13, 154, 16), // "RecognitionState"
QT_MOC_LITERAL(14, 171, 5), // "state"
QT_MOC_LITERAL(15, 177, 14), // "processedFrame"
QT_MOC_LITERAL(16, 192, 5) // "frame"

    },
    "FaceRecognition\0faceDetected\0\0faceRect\0"
    "recognitionSuccess\0userId\0userName\0"
    "confidence\0recognitionFailed\0"
    "registrationCompleted\0success\0message\0"
    "stateChanged\0RecognitionState\0state\0"
    "processedFrame\0frame"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_FaceRecognition[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   44,    2, 0x06 /* Public */,
       4,    3,   47,    2, 0x06 /* Public */,
       8,    0,   54,    2, 0x06 /* Public */,
       9,    3,   55,    2, 0x06 /* Public */,
      12,    1,   62,    2, 0x06 /* Public */,
      15,    1,   65,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QRect,    3,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Float,    5,    6,    7,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool, QMetaType::Int, QMetaType::QString,   10,    5,   11,
    QMetaType::Void, 0x80000000 | 13,   14,
    QMetaType::Void, QMetaType::QImage,   16,

       0        // eod
};

void FaceRecognition::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<FaceRecognition *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->faceDetected((*reinterpret_cast< const QRect(*)>(_a[1]))); break;
        case 1: _t->recognitionSuccess((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< float(*)>(_a[3]))); break;
        case 2: _t->recognitionFailed(); break;
        case 3: _t->registrationCompleted((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 4: _t->stateChanged((*reinterpret_cast< RecognitionState(*)>(_a[1]))); break;
        case 5: _t->processedFrame((*reinterpret_cast< const QImage(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (FaceRecognition::*)(const QRect & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FaceRecognition::faceDetected)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (FaceRecognition::*)(int , const QString & , float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FaceRecognition::recognitionSuccess)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (FaceRecognition::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FaceRecognition::recognitionFailed)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (FaceRecognition::*)(bool , int , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FaceRecognition::registrationCompleted)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (FaceRecognition::*)(RecognitionState );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FaceRecognition::stateChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (FaceRecognition::*)(const QImage & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&FaceRecognition::processedFrame)) {
                *result = 5;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject FaceRecognition::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_FaceRecognition.data,
    qt_meta_data_FaceRecognition,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *FaceRecognition::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FaceRecognition::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_FaceRecognition.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int FaceRecognition::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void FaceRecognition::faceDetected(const QRect & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void FaceRecognition::recognitionSuccess(int _t1, const QString & _t2, float _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void FaceRecognition::recognitionFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void FaceRecognition::registrationCompleted(bool _t1, int _t2, const QString & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void FaceRecognition::stateChanged(RecognitionState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void FaceRecognition::processedFrame(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
