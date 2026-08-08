-module(program).  % Определение модуля с именем 'program'.
-export([start/0]).  % Экспорт функции 'start', без параметров.

start() ->  % Определение функции 'start'.
    A = 20,  % Объявление переменной A.
    B = 4,  % Объявление переменной B.
    Div = A / B,  % Деление A на B.
    Rem = A * B,  % Умножение A на B.

    Pair = {A, B},  % Создание кортежа из A и B.
    io:format("Pair: ~p~n", [Pair]),  % Вывод кортежа.
    io:format("Division: ~p, Remainder: ~p~n", [Div, Rem]),  % Вывод результата деления и остатка.

    EvenCheck = Rem == 0,  % Проверка, делится ли A на B без остатка.

    Result = case EvenCheck of  % Условие на основе проверки EvenCheck.
        true -> "A is divisible by B";  % Если делится — соответствующее сообщение.
        false -> "A is not divisible by B"  % Если не делится — другое сообщение.
    end,

    io:format("Check: ~p~n", [Result]),  % Вывод результата проверки.

    Value = 42,  % Объявление переменной Value.
    if
        Value > 50 -> io:format("Value is big~n");  % Если Value больше 50 — соответствующее сообщение.
        Value < 50 -> io:format("Value is small~n");  % Если меньше — другое сообщение.
        true -> io:format("Value is exactly 50~n")  % Условие по умолчанию — значение равно 50.
    end.
