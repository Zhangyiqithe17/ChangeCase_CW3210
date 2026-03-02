#include "user_my_printf.h"

int my_putchar(int ch)
{
    UART_SendData_8bit(FAC_UARTx, (uint8_t)ch);

    while (UART_GetFlagStatus(FAC_UARTx, UART_FLAG_TXE) == RESET);

    return ch;
}

// 底层打印字符函数
void my_send_char(char chr) {
   my_putchar(chr);
}
// 计算m的n次幂
unsigned long m_pow_n(unsigned long m, unsigned long n) {
   unsigned long ret = 1;
   for (unsigned long i = 0; i < n; i++) {
       ret *= m;
   }
   return ret;
}
// 实现简单的printf函数
int my_printf(const char* format, ...) {
   va_list args;
   va_start(args, format);
   const char* p = format;
   int ret_num = 0;
   uint8_t t;
//    SysTickDelay(3);
   while (*p != '\0') {
       if (*p == '%') {
           p++;
           switch (*p) {
               case 'd': {
                   int val = va_arg(args, int);
                   if (val < 0) {
                       my_send_char('-');
                       val = -val;
                       ret_num++;
                   }
                   int len = 0;
                   int temp = val;
                   while (temp) {
                       len++;
                       temp /= 10;
                   }
                   if(val == 0){
                        my_send_char('0');
                   }else{
                        for (int i = len - 1; i >= 0; i--) {
                            my_send_char((val / m_pow_n(10, i)) % 10 + '0');
                            ret_num++;
                        }
                   }

                   
                   break;
               }
               case 'b': {
                   int val = va_arg(args, int);
                   if (val == 0) {
                        my_send_char('0');
                   }else{
                        my_send_char('1');
                   }    
                   break;
               }
               case 's': {
                   char* str = va_arg(args, char*);
                   while (*str) {
                       my_send_char(*str++);
                       ret_num++;
                   }
                   break;
               }
               case 'c': {
                   char ch = (char)va_arg(args, int);
                   my_send_char(ch);
                   ret_num++;
                   break;
               }
               case 'x': {
                   int val = va_arg(args, int);
                   if (val < 0) {
                       my_send_char('-');
                       val = -val;
                       ret_num++;
                   }
                   int len = 0;
                   int temp = val;
                   while (temp) {
                       len++;
                       temp /= 10;
                   }
                   if(val == 0){
                        my_send_char('0');
                   }else
                   {
                        for (int i = len - 1; i >= 0; i--) {
                            t = (val / m_pow_n(16, i)) % 16;
                            if((t<=9 && t>0) || (i<(len - 1) && t==0))
                                my_send_char(t+'0');
                            else if(t>9)
                                my_send_char(t-10+'A');
                            ret_num++;
                        }
                   }

                   
                   break;
               }
               default:
                   my_send_char('%');
                   my_send_char(*p);
                   ret_num += 2;
                   break;
           }
       } else {
           my_send_char(*p);
           ret_num++;
       }
       p++;
   }
   va_end(args);
   return ret_num;
}
// int main() {
//    my_printf("Hello, %s! Your score is %d.\n", "Alice", 95);
//    return 0;
// }