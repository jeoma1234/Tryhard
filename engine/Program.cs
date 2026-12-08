using Microsoft.PowerFx;
using Microsoft.PowerFx.Types;
using System.Globalization;
using System.Text.Json;
CultureInfo.CurrentCulture = CultureInfo.GetCultureInfo("en-US");
var engine = new RecalcEngine();
string? line;
while ((line = Console.ReadLine()) != null)
{
    try
    {
        var request = JsonSerializer.Deserialize<Request>(line) ?? throw new Exception("Missing request");
        if (request.Reset) engine = new RecalcEngine();
        if (request.Variables != null)
            foreach (var item in request.Variables) engine.UpdateVariable(item.Key, item.Value);
        var check = engine.Check(request.Formula);
        if (!check.IsSuccess) { Console.WriteLine(JsonSerializer.Serialize(new { ok=false, error=string.Join("; ",check.Errors) })); continue; }
        var result = engine.Eval(request.Formula);
        Console.WriteLine(JsonSerializer.Serialize(new { ok=result is not ErrorValue, type=result.Type.ToString(), value=result.ToObject()?.ToString() }));
    }
    catch(Exception ex) { Console.WriteLine(JsonSerializer.Serialize(new { ok=false,error=ex.Message })); }
}
record Request(string Formula, bool Reset=false, Dictionary<string,double>? Variables=null);
