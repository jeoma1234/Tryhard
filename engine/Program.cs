using Microsoft.PowerFx;
using Microsoft.PowerFx.Types;
using System.Globalization;
using System.Text;
CultureInfo.CurrentCulture = CultureInfo.GetCultureInfo("en-US");
Console.InputEncoding = Encoding.UTF8;
Console.OutputEncoding = new UTF8Encoding(false);
var engine = new RecalcEngine();
string? line;
while ((line = Console.ReadLine()) != null)
{
    try
    {
        var formula = Encoding.UTF8.GetString(Convert.FromBase64String(line));
        bool typed = formula.StartsWith("TYPE\t", StringComparison.Ordinal);
        if (typed) formula = formula.Substring(5);
        var typed = formula.StartsWith("TYPE\t", StringComparison.Ordinal);
        if (typed) formula = formula.Substring(5);
        var check = engine.Check(formula);
        if (!check.IsSuccess) { Reply("ERR",string.Join("; ",check.Errors)); continue; }
        var result = engine.Eval(formula);
        if (result is ErrorValue error) { Reply("ERR",string.Join("; ",error.Errors)); continue; }
        if (typed) { Reply("OK",result.Type.ToString()+"\t"+result.ToExpression()); continue; }
        if (typed) { Reply("OK",result.GetType().Name+":"+result.ToExpression()); continue; }
        if (result is NumberValue n) Reply("OK",n.Value.ToString("R",CultureInfo.InvariantCulture));
        else if (result is StringValue s) Reply("OK",s.Value);
        else if (result is BooleanValue b) Reply("OK",b.Value?"true":"false");
        else Reply("OK",result.ToExpression());
    }
    catch(Exception ex) { Reply("ERR",ex.Message); }
}
static void Reply(string status,string value) => Console.WriteLine(status+" "+Convert.ToBase64String(Encoding.UTF8.GetBytes(value)));
