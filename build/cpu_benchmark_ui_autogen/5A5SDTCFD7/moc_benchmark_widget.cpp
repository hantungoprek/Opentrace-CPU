/****************************************************************************
** Meta object code from reading C++ file 'benchmark_widget.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/benchmark/benchmark_widget.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'benchmark_widget.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS = QtMocHelpers::stringData(
    "cpu_benchmark::ui::benchmark::BenchmarkWidget",
    "start_requested",
    "",
    "cpu_benchmark::core::benchmark::BenchmarkConfig",
    "config",
    "cancel_requested",
    "update_estimate_and_controls",
    "handle_start_clicked",
    "sample_monitoring"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS_t {
    uint offsetsAndSizes[18];
    char stringdata0[46];
    char stringdata1[16];
    char stringdata2[1];
    char stringdata3[48];
    char stringdata4[7];
    char stringdata5[17];
    char stringdata6[29];
    char stringdata7[21];
    char stringdata8[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS_t qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS = {
    {
        QT_MOC_LITERAL(0, 45),  // "cpu_benchmark::ui::benchmark:..."
        QT_MOC_LITERAL(46, 15),  // "start_requested"
        QT_MOC_LITERAL(62, 0),  // ""
        QT_MOC_LITERAL(63, 47),  // "cpu_benchmark::core::benchmar..."
        QT_MOC_LITERAL(111, 6),  // "config"
        QT_MOC_LITERAL(118, 16),  // "cancel_requested"
        QT_MOC_LITERAL(135, 28),  // "update_estimate_and_controls"
        QT_MOC_LITERAL(164, 20),  // "handle_start_clicked"
        QT_MOC_LITERAL(185, 17)   // "sample_monitoring"
    },
    "cpu_benchmark::ui::benchmark::BenchmarkWidget",
    "start_requested",
    "",
    "cpu_benchmark::core::benchmark::BenchmarkConfig",
    "config",
    "cancel_requested",
    "update_estimate_and_controls",
    "handle_start_clicked",
    "sample_monitoring"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   44,    2, 0x06,    1 /* Public */,
       5,    0,   47,    2, 0x06,    3 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       6,    0,   48,    2, 0x08,    4 /* Private */,
       7,    0,   49,    2, 0x08,    5 /* Private */,
       8,    0,   50,    2, 0x08,    6 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject cpu_benchmark::ui::benchmark::BenchmarkWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<BenchmarkWidget, std::true_type>,
        // method 'start_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cpu_benchmark::core::benchmark::BenchmarkConfig &, std::false_type>,
        // method 'cancel_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'update_estimate_and_controls'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handle_start_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'sample_monitoring'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void cpu_benchmark::ui::benchmark::BenchmarkWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<BenchmarkWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->start_requested((*reinterpret_cast< std::add_pointer_t<cpu_benchmark::core::benchmark::BenchmarkConfig>>(_a[1]))); break;
        case 1: _t->cancel_requested(); break;
        case 2: _t->update_estimate_and_controls(); break;
        case 3: _t->handle_start_clicked(); break;
        case 4: _t->sample_monitoring(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (BenchmarkWidget::*)(const cpu_benchmark::core::benchmark::BenchmarkConfig & );
            if (_t _q_method = &BenchmarkWidget::start_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (BenchmarkWidget::*)();
            if (_t _q_method = &BenchmarkWidget::cancel_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject *cpu_benchmark::ui::benchmark::BenchmarkWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *cpu_benchmark::ui::benchmark::BenchmarkWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEbenchmarkSCOPEBenchmarkWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int cpu_benchmark::ui::benchmark::BenchmarkWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void cpu_benchmark::ui::benchmark::BenchmarkWidget::start_requested(const cpu_benchmark::core::benchmark::BenchmarkConfig & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void cpu_benchmark::ui::benchmark::BenchmarkWidget::cancel_requested()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
