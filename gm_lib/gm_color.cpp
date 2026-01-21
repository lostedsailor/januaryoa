#include"gm_color.h"

void GmColor::print_color(const char* color_begin, const char* color_end, const char* format, va_list args) {
    // 输出开始颜色
    std::cout << color_begin;

    // 处理格式化输出
    //va_list args;
    //va_start(args, format);
    vprintf(format, args);
    //va_end(args);

    // 重置颜色
    std::cout << color_end << std::endl;
}

void GmColor::red(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_RED, rset_COLOR, format, args);
    va_end(args);
}

void GmColor::green(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_GREEN, rset_COLOR, format, args);
    va_end(args);
}

void GmColor::yellow(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_YELLOW, rset_COLOR, format, args);
    va_end(args);
}

void GmColor::blue(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_BLUE, rset_COLOR, format, args);
    va_end(args);
}

void GmColor::purple(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_MAGENTA, rset_COLOR, format, args);
    va_end(args);
}

void GmColor::cyan(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_CYAN, rset_COLOR, format, args);
    va_end(args);
}

void GmColor::pink(const char* format, ...) {
    va_list args;
    va_start(args, format);
    print_color(bgin_PINK, rset_COLOR, format, args);
    va_end(args);
}





