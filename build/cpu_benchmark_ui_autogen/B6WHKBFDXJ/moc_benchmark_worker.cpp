/****************************************************************************
** Meta object code from reading C++ file 'benchmark_worker.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/common/benchmark_worker.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'benchmark_worker.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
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

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS = QtMocHelpers::stringData(
    "cpu_benchmark::ui::common::BenchmarkWorker",
    "progress_updated",
    "",
    "cpu_benchmark::core::benchmark::ProgressUpdate",
    "update",
    "benchmark_finished",
    "cpu_benchmark::core::benchmark::BenchmarkSessionResult",
    "result"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS_t {
    uint offsetsAndSizes[16];
    char stringdata0[43];
    char stringdata1[17];
    char stringdata2[1];
    char stringdata3[47];
    char stringdata4[7];
    char stringdata5[19];
    char stringdata6[55];
    char stringdata7[7];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS_t qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS = {
    {
        QT_MOC_LITERAL(0, 42),  // "cpu_benchmark::ui::common::Be..."
        QT_MOC_LITERAL(43, 16),  // "progress_updated"
        QT_MOC_LITERAL(60, 0),  // ""
        QT_MOC_LITERAL(61, 46),  // "cpu_benchmark::core::benchmar..."
        QT_MOC_LITERAL(108, 6),  // "update"
        QT_MOC_LITERAL(115, 18),  // "benchmark_finished"
        QT_MOC_LITERAL(134, 54),  // "cpu_benchmark::core::benchmar..."
        QT_MOC_LITERAL(189, 6)   // "result"
    },
    "cpu_benchmark::ui::common::BenchmarkWorker",
    "progress_updated",
    "",
    "cpu_benchmark::core::benchmark::ProgressUpdate",
    "update",
    "benchmark_finished",
    "cpu_benchmark::core::benchmark::BenchmarkSessionResult",
    "result"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       2,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   26,    2, 0x06,    1 /* Public */,
       5,    1,   29,    2, 0x06,    3 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 6,    7,

       0        // eod
};

Q_CONSTINIT const QMetaObject cpu_benchmark::ui::common::BenchmarkWorker::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<BenchmarkWorker, std::true_type>,
        // method 'progress_updated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cpu_benchmark::core::benchmark::ProgressUpdate &, std::false_type>,
        // method 'benchmark_finished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cpu_benchmark::core::benchmark::BenchmarkSessionResult &, std::false_type>
    >,
    nullptr
} };

void cpu_benchmark::ui::common::BenchmarkWorker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<BenchmarkWorker *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->progress_updated((*reinterpret_cast< std::add_pointer_t<cpu_benchmark::core::benchmark::ProgressUpdate>>(_a[1]))); break;
        case 1: _t->benchmark_finished((*reinterpret_cast< std::add_pointer_t<cpu_benchmark::core::benchmark::BenchmarkSessionResult>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< cpu_benchmark::core::benchmark::ProgressUpdate >(); break;
            }
            break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< cpu_benchmark::core::benchmark::BenchmarkSessionResult >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (BenchmarkWorker::*)(const cpu_benchmark::core::benchmark::ProgressUpdate & );
            if (_t _q_method = &BenchmarkWorker::progress_updated; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (BenchmarkWorker::*)(const cpu_benchmark::core::benchmark::BenchmarkSessionResult & );
            if (_t _q_method = &BenchmarkWorker::benchmark_finished; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject *cpu_benchmark::ui::common::BenchmarkWorker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *cpu_benchmark::ui::common::BenchmarkWorker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEcommonSCOPEBenchmarkWorkerENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int cpu_benchmark::ui::common::BenchmarkWorker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

// SIGNAL 0
void cpu_benchmark::ui::common::BenchmarkWorker::progress_updated(const cpu_benchmark::core::benchmark::ProgressUpdate & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void cpu_benchmark::ui::common::BenchmarkWorker::benchmark_finished(const cpu_benchmark::core::benchmark::BenchmarkSessionResult & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
