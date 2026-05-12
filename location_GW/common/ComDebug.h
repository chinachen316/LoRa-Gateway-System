
#ifndef __COMDEBUG__
#define __COMDEBUG__

#include "usart.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>


#define DEBUG_ENABLE

#ifdef DEBUG_ENABLE

#define FILE__NAME (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)

// 最终调用__FILE__NAME__  => 去除带有/路径名称  内部包含FILE__NAME
#define __FILE__NAME__ (strrchr(FILE__NAME, '/') ? strrchr(FILE__NAME, '/') + 1 : FILE__NAME)

#define Debug_printf(format, ...) printf("[%s:%d]" format "\r\n", __FILE__NAME__, __LINE__, ##__VA_ARGS__)


#else
#define DEBUG_ENABLE
#define FILE__NAME
#define __FILE__NAME__
#define Debug_printf(format, ...)

#endif // DEBUG



void ComDebug_Init(void);
//int fputc(int *ch, FILE *File);

#endif // !
