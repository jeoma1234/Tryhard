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
        if (formula == "RESET_SESSION") { engine = new RecalcEngine(); Reply("OK","Sessie gewist"); continue; }
        if (!typed && formula.StartsWith("LET ", StringComparison.Ordinal)) {
            var split = formula.IndexOf('=',4);
            if (split < 5) { Reply("ERR","Gebruik LET naam = formule"); continue; }
            var name = formula.Substring(4,split-4).Trim();
            if (!System.Text.RegularExpressions.Regex.IsMatch(name,@"^[A-Za-z_][A-Za-z0-9_]*$")) { Reply("ERR","Ongeldige variabelenaam"); continue; }
            var value = engine.Eval(formula.Substring(split+1));
            if(value is ErrorValue e) { Reply("ERR",string.Join("; ",e.Errors)); continue; }
            engine.UpdateVariable(name,value); Reply("OK",value.ToExpression()); continue;
        }
        var evaluator = typed ? new RecalcEngine() : engine;
        if (!typed) {
            var set = System.Text.RegularExpressions.Regex.Match(formula, @"^\s*Set\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(.+)\)\s*;?\s*$", System.Text.RegularExpressions.RegexOptions.IgnoreCase | System.Text.RegularExpressions.RegexOptions.Singleline);
            if(set.Success) {
                var value = engine.Eval(set.Groups[2].Value);
                if(value is ErrorValue err) { Reply("ERR",string.Join("; ",err.Errors)); continue; }
                engine.UpdateVariable(set.Groups[1].Value,value); Reply("OK",value.ToExpression()); continue;
            }
        }
        var check = evaluator.Check(formula);
        if (!check.IsSuccess) { Reply("ERR",string.Join("; ",check.Errors)); continue; }
        var result = evaluator.Eval(formula);
        if (result is ErrorValue error) { Reply("ERR",string.Join("; ",error.Errors)); continue; }
        if (typed) { Reply("OK",result.Type.ToString()+"\t"+result.ToExpression()); continue; }
        if (result is NumberValue n) Reply("OK",n.Value.ToString("R",CultureInfo.InvariantCulture));
        else if (result is StringValue s) Reply("OK",s.Value);
        else if (result is BooleanValue b) Reply("OK",b.Value?"true":"false");
        else Reply("OK",result.ToExpression());
    }
    catch(Exception ex) { Reply("ERR",ex.Message); }
}
static void Reply(string status,string value) => Console.WriteLine(status+" "+Convert.ToBase64String(Encoding.UTF8.GetBytes(value)));
