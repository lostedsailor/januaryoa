#ifndef GM_COLOR__HHH_H
#define GM_COLOR__HHH_H

#include <iostream>
#include <cstdarg> // 用于可变参数函数
#include <cstdio>  // 用于 vprintf

class GmColor
{
   private:
      const char* bgin_RED     = "\033[31m";
      const char* bgin_GREEN   = "\033[32m";
      const char* bgin_YELLOW  = "\033[33m";
      const char* bgin_BLUE    = "\033[34m";
      const char* bgin_MAGENTA = "\033[35m"; // 洋红色/紫色
      const char* bgin_CYAN    = "\033[36m";
      const char* bgin_WHITE   = "\033[37m";
      const char* bgin_BLACK   = "\033[30m";
      const char* bgin_PINK    = "\033[95m";

      const char* rset_COLOR  = "\033[0m";
      void print_color(const char* color_begin, const char* color_end, const char* format, va_list args);
   public:
      void red(const char* format, ...);
      void green(const char* format, ...);
      void yellow(const char* format, ...);
      void blue(const char* format, ...);
      void purple(const char* format, ...);
      void cyan(const char* format, ...);
      void pink(const char* format, ...);
};

















#endif 
