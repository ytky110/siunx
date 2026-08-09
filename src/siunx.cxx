#include <iostream>
#include <string>
#include <unordered_map>

#include <cstdlib>

#define VERSION "1.0.0"
#define DATE "2026-05-03"
#define USAGE "usage: siunx <value> <from_unit> <to_unit>"

using std::cout;
using std::cerr;
using std::endl;

enum class Unit {
    null = 0,

    m,
    dam, dm, hm, cm,
    km, mm, Mm, um,
    Gm, nm,

    countm,

    g,
    dag, dg, hg, cg,
    kg, mg, Mg, ug,
    Gg, ng,

    countg,

    m2,
    dam2, dm2, hm2, cm2,
    km2, mm2,

    countm2,
};

struct arg_t {
    double value;
    std::string from;
    std::string to;
};

int analyz_arg(arg_t* arg, int argc, char** argv);

int convert(double value, std::string from, std::string to, double* result);
int convert_m(double value, std::string to, double* result);
int convert_g(double value, std::string to, double* result);
int convert_m2(double value, std::string to, double* result);

Unit unit_to_enum(std::string unit);
std::string enum_to_unit(Unit unit);

void help();
void version();

int main(int argc, char** argv)
{
    int ret = 0;
    arg_t arg;
    double result;

    ret = analyz_arg(&arg, argc, argv);
    if (ret)
        return ret;

    ret = convert(arg.value, arg.from, arg.to, &result);
    if (ret)
        return ret;

    cout << arg.value << " " << arg.from
         << " = "
         << result    << " " << arg.to
         << endl;

    return ret;
}

int analyz_arg(arg_t* arg, int argc, char** argv)
{
    char* endptr;
    std::string first;

    *arg = {};

    if (argc < 2) {
        cerr << USAGE << endl;
        return 2;
    }

    first = argv[1];
    if (first == "--help"
    || first == "-h") {
        help();
        std::exit(0);
    } else if (first == "--version"
    || first == "-v") {
        version();
        std::exit(0);
    }

    if (argc < 4) {
        cerr << USAGE << endl;
        return 2;
    }

    arg->value = std::strtod(argv[1], &endptr);

    if (endptr == argv[1]
    || *endptr != '\0') {
        cerr << USAGE << "\n"
            "siunx: value must be a number."
          << endl;
        return 2;
    }

    arg->from = argv[2];
    arg->to = argv[3];

    return 0;
}

int convert(double value, std::string from, std::string to, double* result)
{
    Unit from_u;

    from_u = unit_to_enum(from);

    switch (from_u) {
    case Unit::m:
        return convert_m(value, to, result);
    case Unit::dam:
        return convert_m(value * 10, to, result);
    case Unit::dm:
        return convert_m(value / 10, to, result);
    case Unit::hm:
        return convert_m(value * 100, to, result);
    case Unit::cm:
        return convert_m(value / 100, to, result);
    case Unit::km:
        return convert_m(value * 1000, to, result);
    case Unit::mm:
        return convert_m(value / 1000, to, result);
    case Unit::Mm:
        return convert_m(value * 1000000, to, result);
    case Unit::um:
        return convert_m(value / 1000000, to, result);
    case Unit::Gm:
        return convert_m(value * 1000000000, to, result);
    case Unit::nm:
        return convert_m(value / 1000000000, to, result);

    case Unit::g:
        return convert_g(value, to, result);
    case Unit::dag:
        return convert_g(value * 10, to, result);
    case Unit::dg:
        return convert_g(value / 10, to, result);
    case Unit::hg:
        return convert_g(value * 100, to, result);
    case Unit::cg:
        return convert_g(value / 100, to, result);
    case Unit::kg:
        return convert_g(value * 1000, to, result);
    case Unit::mg:
        return convert_g(value / 1000, to, result);
    case Unit::Mg:
        return convert_g(value * 1000000, to, result);
    case Unit::ug:
        return convert_g(value / 1000000, to, result);
    case Unit::Gg:
        return convert_g(value * 1000000000, to, result);
    case Unit::ng:
        return convert_g(value / 1000000000, to, result);

    case Unit::m2:
        return convert_m2(value, to, result);
    case Unit::dam2:
        return convert_m2(value * 100, to, result);
    case Unit::dm2:
        return convert_m2(value / 100, to, result);
    case Unit::hm2:
        return convert_m2(value * 10000, to, result);
    case Unit::cm2:
        return convert_m2(value / 10000, to, result);
    case Unit::km2:
        return convert_m2(value * 1000000, to, result);
    case Unit::mm2:
        return convert_m2(value / 1000000, to, result);

    case Unit::null:
        cerr << "siunx: " << from << ": Unknown unit.\n"
            "Use --help for more information." << endl;
        return 2;

    default:
        cerr << "siunx: debug: Unknown Unit value: " << (int) from_u << endl;
        return 1;
    }

    return 0;
}

int convert_m(double value, std::string to, double* result)
{
    Unit to_u = unit_to_enum(to);

    switch (to_u) {
    case Unit::m:   *result = value;        break;
    case Unit::dam: *result = value / 10;   break;
    case Unit::dm:  *result = value * 10;   break;
    case Unit::hm:  *result = value / 100;  break;
    case Unit::cm:  *result = value * 100;  break;
    case Unit::km:  *result = value / 1000; break;
    case Unit::mm:  *result = value * 1000; break;
    case Unit::Mm:  *result = value / 1000000;    break;
    case Unit::um:  *result = value * 1000000;    break;
    case Unit::Gm:  *result = value / 1000000000; break;
    case Unit::nm:  *result = value * 1000000000; break;

    case Unit::null:
        cerr << "siunx: " << to
             <<  ": Unknown unit" << endl;
        return 2;

    default:
        cerr << "siunx: " << to
             << ": Incompatible unit with m (Length)" << endl;
        return 2;
    }

    return 0;
}

int convert_g(double value, std::string to, double* result)
{
    Unit to_u = unit_to_enum(to);

    switch (to_u) {
    case Unit::g:   *result = value;        break;
    case Unit::dag: *result = value / 10;   break;
    case Unit::dg:  *result = value * 10;   break;
    case Unit::hg:  *result = value / 100;  break;
    case Unit::cg:  *result = value * 100;  break;
    case Unit::kg:  *result = value / 1000; break;
    case Unit::mg:  *result = value * 1000; break;
    case Unit::Mg:  *result = value / 1000000;    break;
    case Unit::ug:  *result = value * 1000000;    break;
    case Unit::Gg:  *result = value / 1000000000; break;
    case Unit::ng:  *result = value * 1000000000; break;

    case Unit::null:
        cerr << "siunx: " << to
             <<  ": Unknown unit" << endl;
        return 2;

    default:
        cerr << "siunx: " << to
             << ": Incompatible unit with g (Mass)" << endl;
        return 2;
    }

    return 0;
}

int convert_m2(double value, std::string to, double* result)
{
    Unit to_u = unit_to_enum(to);

    switch (to_u) {
    case Unit::m2:   *result = value;           break;
    case Unit::dam2: *result = value / 100;     break;
    case Unit::dm2:  *result = value * 100;     break;
    case Unit::hm2:  *result = value / 10000;   break;
    case Unit::cm2:  *result = value * 10000;   break;
    case Unit::km2:  *result = value / 1000000; break;
    case Unit::mm2:  *result = value * 1000000; break;

    case Unit::null:
        cerr << "siunx: " << to
             <<  ": Unknown unit" << endl;
        return 2;

    default:
        cerr << "siunx: " << to
             << ": Incompatible unit with g (Mass)" << endl;
        return 2;
    }

    return 0;
}

Unit unit_to_enum(std::string unit)
{
    static const std::unordered_map<std::string, Unit> table = {
        {"m", Unit::m},
        {"dam", Unit::dam},
        {"dm", Unit::dm},
        {"hm", Unit::hm},
        {"cm", Unit::cm},
        {"km", Unit::km},
        {"mm", Unit::mm},
        {"Mm", Unit::Mm},
        {"um", Unit::um},
        {"Gm", Unit::Gm},
        {"nm", Unit::nm},

        {"g", Unit::g},
        {"dag", Unit::dag},
        {"dg", Unit::dg},
        {"hg", Unit::hg},
        {"cg", Unit::cg},
        {"kg", Unit::kg},
        {"mg", Unit::mg},
        {"Mg", Unit::Mg},
        {"ug", Unit::ug},
        {"Gg", Unit::Gg},
        {"ng", Unit::ng},

        {"m2", Unit::m2},
        {"dam2", Unit::dam2},
        {"dm2", Unit::dm2},
        {"hm2", Unit::hm2},
        {"cm2", Unit::cm2},
        {"km2", Unit::km2},
        {"mm2", Unit::mm2},
    };

    auto it = table.find(unit);
    if (it != table.end())
        return it->second;

    return Unit::null;
}

std::string enum_to_unit(Unit unit)
{
    static const std::unordered_map<Unit, std::string> table = {
        {Unit::m, "m"},
        {Unit::dam, "dam"},
        {Unit::dm, "dm"},
        {Unit::hm, "hm"},
        {Unit::cm, "cm"},
        {Unit::km, "km"},
        {Unit::mm, "mm"},
        {Unit::Mm, "Mm"},
        {Unit::um, "um"},
        {Unit::Gm, "Gm"},
        {Unit::nm, "nm"},

        {Unit::g, "g"},
        {Unit::dag, "dag"},
        {Unit::dg, "dg"},
        {Unit::hg, "hg"},
        {Unit::cg, "cg"},
        {Unit::kg, "kg"},
        {Unit::mg, "mg"},
        {Unit::Mg, "Mg"},
        {Unit::ug, "ug"},
        {Unit::Gg, "Gg"},
        {Unit::ng, "ng"},

        {Unit::m2, "m2"},
        {Unit::dam2, "dam2"},
        {Unit::dm2, "dm2"},
        {Unit::hm2, "hm2"},
        {Unit::cm2, "cm2"},
        {Unit::km2, "km2"},
        {Unit::mm2, "mm2"},
    };

    auto it = table.find(unit);
    if (it != table.end())
        return it->second;

    return "";
}

void help()
{
    int i;

    cout << USAGE
     << "\n\n"
        "Supported units:\n";

    cout <<
        "   Length:\n"
        "       ";
    for (i = (int)Unit::m; i < (int)Unit::countm; i++)
        cout << enum_to_unit((Unit)i) << " ";

    cout << "\n"
        "   Mass:\n"
        "       ";
    for (i = (int)Unit::g; i < (int)Unit::countg; i++)
        cout << enum_to_unit((Unit)i) << " ";

    cout << "\n"
        "   Area:\n"
        "       ";
    for (i = (int)Unit::m2; i < (int)Unit::countm2; i++)
        cout << enum_to_unit((Unit)i) << " ";

    cout << endl;
}

void version()
{
    cout << "siunx  " << VERSION << "\n"
        "Unit converter\n"
        "\n"
        "by Yutaka Goy\n"
        "in C++, on"
      << DATE << endl;
}
