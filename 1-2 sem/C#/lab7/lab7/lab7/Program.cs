using lab7;
squareexpression eq1 = new squareexpression(1, -3, 2);
Console.WriteLine($"Equation 1: {(string)eq1}");

squareexpression eq2 = new squareexpression(2, -5, 3);
Console.WriteLine($"Equation 2: {(string)eq2}");

Console.WriteLine($"Equation 1 == Equation 2: {eq1 == eq2}");
Console.WriteLine($"Equation 1 != Equation 2: {eq1 != eq2}");

squareexpression eq3 = eq1 + 2;
Console.WriteLine($"Equation 3: {(string)eq3}");

squareexpression eq4 = eq2 - 1;
Console.WriteLine($"Equation 4: {(string)eq4}");

squareexpression eq5 = ++eq1;
Console.WriteLine($"Equation 5: {(string)eq5}");

squareexpression eq6 = --eq2;
Console.WriteLine($"Equation 6: {(string)eq6}");

squareexpression eq7 = eq1 * 2;
Console.WriteLine($"Equation 7: {(string)eq7}");

squareexpression eq8 = eq2 / 2;
Console.WriteLine($"Equation 8: {(string)eq8}");

int a = (int)eq1;
Console.WriteLine($"a = {a}");

squareexpression eq9 = new squareexpression(a, 0, 0);
Console.WriteLine($"Equation 9: {(string)eq9}");

Console.WriteLine($"Equation 1 has solution: {eq1.hasSolution}");
if (eq1.hasSolution)
{
    Console.WriteLine($"x1 = {eq1.x1}, x2 = {eq1.x2}");
}

Console.WriteLine($"Equation 2 has solution: {eq2.hasSolution}");
if (eq2.hasSolution)
{
    Console.WriteLine($"x1 = {eq2.x1}, x2 = {eq2.x2}");
}