/***********************************
 @author: YuZhangWang
 @date: 2022/6/18 11:50:46
 @link: https://www.yuzhang.wang/
***********************************/
#include <iostream>

using namespace std;

class Complex  // 复数类

{
public:
    Complex()
        : Real(0)
        , Imag(0)
    {
    }  // 缺省构造函数

    Complex(double Real, double Imag);  // 带参数的构造函数

    Complex(const Complex& C);  // 拷贝构造函数

    ~Complex()
    {
    }  // 析构函数

    // （1） = () [] ->只能重载为成员函数（赋值运算符只能重载成员函数）

    Complex& operator=(const Complex& Right);

    // （2）所有的一元运算符建议重载为成员函数

    Complex& operator++();  // 前置运算符 ++c

    Complex operator++(int);  // 后置运算符 c++

    Complex& operator--();  // 前置运算符 --c

    Complex operator--(int);  // 后置运算符 c--

    // （3）具有自赋值的二元运算符建议重载为成员函数

    //+= -= /= *= &= |= ~= %= >>= <<=

    Complex& operator+=(const Complex& Right);

    Complex& operator-=(const Complex& Right);

    // （4）其他二元运算符建议重载为友元函数（+ - * / < >等)

    friend Complex operator+(const Complex& Left, const Complex& Right);

    friend Complex operator-(const Complex& Left, const Complex& Right);

    // （5）输入/输出流运算符只能重载为友元函数

    friend istream& operator>>(istream& Input, Complex& C);

    friend ostream& operator<<(ostream& Output, const Complex& C);

private:
    double Real;  // real number

    double Imag;  // imaginary number
};

Complex::Complex(double Real, double Imag)
{
    // cout << "Complex General Construnctor!" << endl;

    this->Real = Real;

    this->Imag = Imag;
}

// 拷贝构造函数

Complex::Complex(const Complex& C)
{
    // cout << "Complex copy constructor!" << endl;

    Real = C.Real;

    Imag = C.Imag;
}

// （1） = () [] ->只能重载为成员函数（赋值运算符只能重载成员函数）

Complex& Complex::operator=(const Complex& Right)
{
    if (this == &Right)  // 检查自赋值
    {
        return *this;
    }

    Real = Right.Real;

    Imag = Right.Imag;

    return *this;
}

// （2）所有的一元运算符建议重载为成员函数

Complex& Complex::operator++()
{
    ++Real;
    ++Imag;
    return *this;
}

Complex Complex::operator++(int)
{
    Complex Temp = *this;  // 调用拷贝构造函数
    ++Real;
    ++Imag;
    return Temp;  // 局部对象不能返回引用（reference）
}

Complex& Complex::operator--()
{
    --Real;
    --Imag;
    return *this;
}

Complex Complex::operator--(int)
{
    Complex Temp = *this;  // 调用拷贝构造函数
    --Real;
    --Imag;
    return Temp;
}

// （3）具有自赋值的二元运算符建议重载为成员函数

//+= -= /= *= &= |= ~= %= >>= <<=

Complex& Complex::operator+=(const Complex& Right)
{
    Real += Right.Real;
    Imag += Right.Imag;
    return *this;
}

Complex& Complex::operator-=(const Complex& Right)
{
    Real -= Right.Real;
    Imag -= Right.Imag;
    return *this;
}

// （4）二元运算符建议重载为友元函数

Complex operator+(const Complex& Left, const Complex& Right)
{
    Complex Temp;
    Temp.Real = Left.Real + Right.Real;
    Temp.Imag = Left.Imag + Right.Imag;
    return Temp;
}

Complex operator-(const Complex& Left, const Complex& Right)
{
    Complex Temp;
    Temp.Real = Left.Real - Right.Real;
    Temp.Imag = Left.Imag - Right.Imag;
    return Temp;
}

// （5）输入/输出流运算符只能重载为友元函数

istream& operator>>(istream& Input, Complex& C)
{
    Input >> C.Real >> C.Imag;
    return Input;
}

ostream& operator<<(ostream& Output, const Complex& C)
{
    if ((C.Real == 0 && C.Imag == 0) || (C.Real != 0))
    {
        Output << C.Real;
    }

    if (C.Imag != 0)
    {
        if ((C.Imag > 0) && (C.Real != 0))
        {  // 虚部为正，中间“+”号
            Output << "+";
        }
        Output << C.Imag << "i";
    }
    return Output;
}

int main()
{
    Complex A(10, 10), B(20, 20);
    Complex C1, C2;
    C1 = ++A;  // 前置自加
    cout << "a: " << A << endl;
    cout << "c1: " << C1 << endl;
    C2 = B++;  // 后置自加
    cout << "b " << B << endl;
    cout << "c2 " << C2 << endl;
    return 0;
}
