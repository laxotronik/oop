
#include <iostream>
#include <iomanip>
#include <bitset>
#include <cstring>
#include <limits>
#include <cstdint>
#include <string>
#include <stdexcept>
using namespace std;

void integerBits(int32_t value) {
    uint32_t u; memcpy(&u,&value,sizeof u);
    cout<<"int32 = "<<value<<"\nЗнаковый бит: "<<(u>>31)
        <<"\nЗначащие биты: "<<bitset<31>(u&0x7FFFFFFFu)
        <<"\nВсе биты: "<<bitset<32>(u)<<"\n";
}
void floatBits(float x) {
    uint32_t u; memcpy(&u,&x,sizeof u);
    unsigned s=u>>31, e=(u>>23)&255u, f=u&0x7fffffu;
    cout<<setprecision(9)<<"float = "<<x<<"\nЗнак: "<<s
        <<"\nПорядок (8): "<<bitset<8>(e)<<" (поле "<<e<<")"
        <<"\nМантисса (23): "<<bitset<23>(f)
        <<"\nВсе биты: "<<bitset<1>(s)<<" "<<bitset<8>(e)<<" "<<bitset<23>(f);
    if(e==0 && f) cout<<"\nКласс: денормализованное число";
    else if(e==0) cout<<"\nКласс: ноль";
    else if(e==255 && f==0) cout<<"\nКласс: бесконечность";
    else if(e==255) cout<<"\nКласс: NaN";
    else cout<<"\nКласс: нормализованное число";
    cout<<"\n";
}
void doubleBits(double x) {
    uint64_t u; memcpy(&u,&x,sizeof u);
    uint64_t s=u>>63, e=(u>>52)&0x7ffull, f=u&0xfffffffffffffull;
    cout<<setprecision(17)<<"double = "<<x<<"\nЗнак: "<<s
        <<"\nПорядок (11): "<<bitset<11>(e)<<" (поле "<<e<<")"
        <<"\nМантисса (52): "<<bitset<52>(f)
        <<"\nВсе биты: "<<bitset<1>(s)<<" "<<bitset<11>(e)<<" "<<bitset<52>(f);
    if(e==0 && f) cout<<"\nКласс: денормализованное число";
    else if(e==0) cout<<"\nКласс: ноль";
    else if(e==2047 && f==0) cout<<"\nКласс: бесконечность";
    else if(e==2047) cout<<"\nКласс: NaN";
    else cout<<"\nКласс: нормализованное число";
    cout<<"\n";
}
uint32_t modifyBit(uint32_t x,unsigned pos,char op) {
    if(pos>=32) throw out_of_range("Позиция бита: 0..31");
    uint32_t mask=uint32_t(1)<<pos;
    if(op=='1') return x|mask;
    if(op=='0') return x&~mask;
    if(op=='^') return x^mask;
    throw invalid_argument("Операция: 1, 0 или ^");
}
void invertFloatMantissa(float x) {
    uint32_t u; memcpy(&u,&x,sizeof u);
    u ^= 0x007fffffu;
    float result; memcpy(&result,&u,sizeof result);
    cout<<"Инверсия мантиссы float (только биты 0..22)\n";
    cout<<"До:    "; uint32_t before; memcpy(&before,&x,sizeof before); cout<<bitset<32>(before);
    cout<<"\nПосле: "<<bitset<32>(u)<<"\nНовое значение: "<<setprecision(9)<<result<<"\n";
}
int main() {
    cout<<"=== 1. Размеры типов ===\n";
    cout<<left<<setw(14)<<"Тип"<<setw(12)<<"Байт"<<"Бит\n";
    cout<<setw(14)<<"bool"<<setw(12)<<sizeof(bool)<<sizeof(bool)*8<<"\n";
    cout<<setw(14)<<"char"<<setw(12)<<sizeof(char)<<sizeof(char)*8<<"\n";
    cout<<setw(14)<<"short int"<<setw(12)<<sizeof(short)<<sizeof(short)*8<<"\n";
    cout<<setw(14)<<"int"<<setw(12)<<sizeof(int)<<sizeof(int)*8<<"\n";
    cout<<setw(14)<<"long int"<<setw(12)<<sizeof(long)<<sizeof(long)*8<<"\n";
    cout<<setw(14)<<"long long"<<setw(12)<<sizeof(long long)<<sizeof(long long)*8<<"\n";
    cout<<setw(14)<<"float"<<setw(12)<<sizeof(float)<<sizeof(float)*8<<"\n";
    cout<<setw(14)<<"double"<<setw(12)<<sizeof(double)<<sizeof(double)*8<<"\n";
    cout<<setw(14)<<"long double"<<setw(12)<<sizeof(long double)<<sizeof(long double)*8<<"\n";

    cout<<"\n=== 2. Целые числа ===\n"; integerBits(42); integerBits(-42);
    cout<<"\n=== 3. IEEE 754 float ===\n";
    floatBits(3.1415926f); floatBits(-12.5f); floatBits(numeric_limits<float>::denorm_min());
    cout<<"\n=== 4. IEEE 754 double ===\n";
    doubleBits(3.141592653589793); doubleBits(-0.125); doubleBits(numeric_limits<double>::denorm_min());

    cout<<"\n=== 5. Изменение произвольного бита ===\n";
    uint32_t v=42;
    cout<<"Исходное: "<<bitset<32>(v)<<"\nУстановить бит 7: "<<bitset<32>(modifyBit(v,7,'1'))
        <<"\nСбросить бит 3: "<<bitset<32>(modifyBit(v,3,'0'))
        <<"\nИнвертировать бит 1: "<<bitset<32>(modifyBit(v,1,'^'))<<"\n";

    cout<<"\n=== 6. Побитовые операции ===\n";
    uint8_t a=0xac,b=0x0f;
    cout<<"a      "<<bitset<8>(a)<<"\nb      "<<bitset<8>(b)
        <<"\na & b  "<<bitset<8>(a&b)<<"\na | b  "<<bitset<8>(a|b)
        <<"\na ^ b  "<<bitset<8>(a^b)<<"\na << 1 "<<bitset<8>(uint8_t(a<<1))
        <<"\na >> 1 "<<bitset<8>(a>>1)<<"\n";

    cout<<"\n=== 7. Индивидуальное задание: инверсия мантиссы float ===\n";
    invertFloatMantissa(1.5f);
    cout<<"\nРазмеры типов зависят от платформы и компилятора.\n";
}
