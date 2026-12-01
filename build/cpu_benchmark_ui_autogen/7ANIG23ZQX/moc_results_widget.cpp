/****************************************************************************
** Meta object code from reading C++ file 'results_widget.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/results/results_widget.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'results_widget.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS = QtMocHelpers::stringData(
    "cpu_benchmark::ui::results::ResultsWidget",
    "handle_export_json",
    "",
    "handle_export_csv"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS_t {
    uint offsetsAndSizes[8];
    char stringdata0[42];
    char stringdata1[19];
    char stringdata2[1];
    char stringdata3[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS_t qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS = {
    {
        QT_MOC_LITERAL(0, 41),  // "cpu_benchmark::ui::results::R..."
        QT_MOC_LITERAL(42, 18),  // "handle_export_json"
        QT_MOC_LITERAL(61, 0),  // ""
        QT_MOC_LITERAL(62, 17)   // "handle_export_csv"
    },
    "cpu_benchmark::ui::results::ResultsWidget",
    "handle_export_json",
    "",
    "handle_export_csv"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       2,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   26,    2, 0x08,    1 /* Private */,
       3,    0,   27,    2, 0x08,    2 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject cpu_benchmark::ui::results::ResultsWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ResultsWidget, std::true_type>,
        // method 'handle_export_json'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handle_export_csv'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void cpu_benchmark::ui::results::ResultsWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ResultsWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->handle_export_json(); break;
        case 1: _t->handle_export_csv(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *cpu_benchmark::ui::results::ResultsWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *cpu_benchmark::ui::results::ResultsWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEresultsSCOPEResultsWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int cpu_benchmark::ui::results::ResultsWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 2;
    }
    return _id;
}
QT_WARNING_POP
