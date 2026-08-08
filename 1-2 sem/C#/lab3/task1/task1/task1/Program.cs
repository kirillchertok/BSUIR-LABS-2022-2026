using task1;
using task1.Services;

//
expression.solve();
//
Console.WriteLine("Функции 1 задания\nВведите значения для функции min(a,b)");
double x = Convert.ToDouble(Console.ReadLine());
double y = Convert.ToDouble(Console.ReadLine());
double res = math.min(x, 2*y+x) - math.min(7*x+2*y,y);
Console.WriteLine($"Результат min(x,2y+x)-min(7x+2y,y) : {res}");
//
Console.WriteLine("Введите значения для функции max(a,b)");
x = Convert.ToDouble(Console.ReadLine());
y = Convert.ToDouble(Console.ReadLine());
res = math.max(x, 2 * y + x) - math.max(7 * x + 2 * y, y);
Console.WriteLine($"Результат max(x,2y+x)-max(7x+2y,y) : {res}");
//
Console.WriteLine("Введите значения для функции f(x) [x - sinx]");
x = Convert.ToDouble(Console.ReadLine());
y = Convert.ToDouble(Console.ReadLine());
res = math.min(math.fx(x),math.fx(y));
if(math.fx(x) < math.fx(y))
{
    Console.WriteLine($"Фунция принимает наименьшее значение : {res} в первой точке");
}
if (math.fx(x) > math.fx(y))
{
    Console.WriteLine($"Фунция принимает наименьшее значение : {res} во второй точке");
}
if (math.fx(x) == math.fx(y))
{
    Console.WriteLine($"Значения функции равны между собой и принимают значение : {res}");
}
//
Console.WriteLine("Введите значения для функции f(x) [cosx-sin2x]");
x = Convert.ToDouble(Console.ReadLine());
y = Convert.ToDouble(Console.ReadLine());
res = math.min(math.fx2(x), math.fx2(y));
if (math.fx2(x) < math.fx2(y))
{
    Console.WriteLine($"Фунция принимает наименьшее значение : {res} в первой точке");
}
if (math.fx2(x) > math.fx2(y))
{
    Console.WriteLine($"Фунция принимает наименьшее значение : {res} во второй точке");
}
if (math.fx2(x) == math.fx2(y))
{
    Console.WriteLine($"Значения функции равны между собой и принимают значение : {res}");
}
//
Console.WriteLine("Введите значения для функции f(n) [n^2]");
int intx = Convert.ToInt32(Console.ReadLine());
res = math.fn(intx);
double reseverytime = math.fn(2) + math.fn(3) + math.fn(4);
Console.WriteLine($"Результат введенного значение : {res}\nРезультат 2^2+3^2+4^2 : {reseverytime}");
//
Console.WriteLine("Введите значения для функции f(n,x) [x^n/n]");
x = Convert.ToDouble(Console.ReadLine());
res = math.fxn(2, x) + math.fxn(4, x) + math.fxn(6, x);
Console.WriteLine($"Результат x^2/2 + x^4/4 + x^6/6 : {res}");
//
Console.WriteLine("Введите значения для функции которая число, кратное 2, уменьшает в 2 раза, а остальные числа увеличивает на 3");
int intn = Convert.ToInt32(Console.ReadLine());
math.zeroordivide(ref intn);
Console.WriteLine($"Результат : {intn}");
//
Console.WriteLine("Введите значения для функции которая в двузначном числе меняет цифры местами, а остальные числа оставляет без изменения");
intn = Convert.ToInt32(Console.ReadLine());
math.twonumber(ref intn);
Console.WriteLine($"Результат : {intn}");
//
Console.WriteLine("Введите значения для функции которая в трехзначном числе меняет местами \r\nпервую с последней цифрой, а остальные числа оставляет без изменения");
intn = Convert.ToInt32(Console.ReadLine());
math.twonumber(ref intn);
Console.WriteLine($"Результат : {intn}");
