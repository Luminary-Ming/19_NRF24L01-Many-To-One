#include "calculator.h"
#include "oled.h"

void calc_init(Calculator_t *calc)//初始化计算器的状态，将所有元素清零
{
    calc->num1 = 0;
    calc->num2 = 0;
    calc->result = 0;
    calc->oper = 0;
    calc->step = 0;
}



void calc_process_key(Calculator_t *calc, uint8_t key)
{
    // 清除键 (#)
    if(key == '#')
    {
        calc_clear(calc);
        OLED_Clear();
        OLED_ShowString(0, 0, (unsigned char *)"Calculator", 16);
        OLED_ShowString(0, 2, (unsigned char *)"0", 16);
        return;
    }
    
    //计算键 (=)
    if(key == '=')
    {
        if(calc->step == 2)  
        {
            calc_compute(calc);
            
            // 显示结果
            OLED_ShowString(0, 4, (unsigned char *)"=", 16);
            OLED_ShowNum(16, 4, calc->result, 8, 16);
            
            //将结果作为第一个数，继续运算
            calc->num1 = calc->result;
            calc->num2 = 0;
            calc->step = 0;
        }
        return;
    }
		//数字键
		if(key >= '0' && key <= '9')
    {
        uint8_t num = key - '0';
        
        if(calc->step == 0)  //输入第一个数
        {
            calc->num1 = calc->num1 * 10 + num;
            OLED_ShowNum(0, 2, calc->num1, 8, 16);
        }
        else if(calc->step == 1) //输入运算符结束，转到输入第二个数
        {
            calc->step = 2;
            calc->num2 = calc->num2 * 10 + num;
            OLED_ShowNum(64, 2, calc->num2, 8, 16);
        }
        else if(calc->step == 2)  // 输入第二个数
        {
            calc->num2 = calc->num2 * 10 + num;
            OLED_ShowNum(0, 2, calc->num2, 8, 16);
        }
    }
		
		//运算符处理
		  if(key == '+' || key == '-' || key == '*' || key == '/')
    {
        if(calc->step == 0) //第一个数输入完，step1时输入运算符
        {
            calc->oper = key;
            calc->step = 1;
            
            //显示运算符
            OLED_ShowChar(32, 2, calc->oper, 16);
        }
        else if(calc->step == 2)  //输入完第二个数，按运算符时进行计算，再开始新运算
        {
            calc_compute(calc);
            
            //显示当前结果
            OLED_ShowString(0, 4, (unsigned char *)"=", 16);
            OLED_ShowNum(16, 4, calc->result, 8, 16);
            
            //结果作为第一个数，继续计算
            calc->num1 = calc->result;
            calc->num2 = 0;
            calc->oper = key;
            calc->step = 1;
            
            //显示新运算符
            OLED_ShowChar(80, 2, calc->oper, 16);
        }
    }
}
		
		void calc_compute(Calculator_t *calc)
{
    switch(calc->oper)
    {
        case '+': calc->result = calc->num1 + calc->num2; break;
        case '-': calc->result = calc->num1 - calc->num2; break;
        case '*': calc->result = calc->num1 * calc->num2; break;
        case '/': 
            if(calc->num2 != 0)
                calc->result = calc->num1 / calc->num2;
            else
                OLED_ShowString(0, 6, (unsigned char *)"Err: /0", 16);
            break;
        default: calc->result = 0;
    }
}
		
void calc_clear(Calculator_t *calc)
{
    calc->num1 = 0;
    calc->num2 = 0;
    calc->result = 0;
    calc->oper = 0;
    calc->step = 0;
}
		
		
	