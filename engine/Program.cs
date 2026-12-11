using Microsoft.PowerFx;
using Microsoft.PowerFx.Types;
using System.Globalization;
using System.Text;
CultureInfo.CurrentCulture = CultureInfo.GetCultureInfo("en-US");
Console.InputEncoding = Encoding.UTF8;
Console.OutputEncoding = new UTF8Encoding(false);
var engine = NewSession();
string? line;
while ((line = Console.ReadLine()) != null)
{
    try
    {
        var formula = Encoding.UTF8.GetString(Convert.FromBase64String(line));
        bool typed = formula.StartsWith("TYPE\t", StringComparison.Ordinal);
        if (typed) formula = formula.Substring(5);
        if (!typed && formula == "RESET_SESSION") { engine = NewSession(); Reply("OK","Sessie gewist"); continue; }
        if (!typed && formula.StartsWith("LET ", StringComparison.Ordinal)) {
            var split = formula.IndexOf('=',4);
            if (split < 5) { Reply("ERR","Gebruik LET naam = formule"); continue; }
            var name = formula.Substring(4,split-4).Trim();
            if (!System.Text.RegularExpressions.Regex.IsMatch(name,@"^[A-Za-z_][A-Za-z0-9_]*$")) { Reply("ERR","Ongeldige variabelenaam"); continue; }
            var value = engine.Eval(formula.Substring(split+1));
            if(value is ErrorValue e) { Reply("ERR",string.Join("; ",e.Errors)); continue; }
            engine.UpdateVariable(name,value); Reply("OK",value.ToExpression()); continue;
        }
        var evaluator = typed ? NewSession() : engine;
        if (!typed) {
          var statements = SplitStatements(formula);
          if(statements.Count>1 || System.Text.RegularExpressions.Regex.IsMatch(formula,@"^\s*(Set|UpdateContext|Collect|ClearCollect|RemoveIf|Remove|Patch)\s*\(",System.Text.RegularExpressions.RegexOptions.IgnoreCase)) {
            FormulaValue? last=null;
            foreach(var statement in statements) {
              var mutation=System.Text.RegularExpressions.Regex.Match(statement,@"^\s*(Patch|Remove)\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(.+)\)\s*$",System.Text.RegularExpressions.RegexOptions.IgnoreCase|System.Text.RegularExpressions.RegexOptions.Singleline);
              if(mutation.Success){
                var name=mutation.Groups[2].Value;
                var mutationArgs=SplitStatements(mutation.Groups[3].Value, ',');
                bool patch=mutation.Groups[1].Value.Equals("Patch",StringComparison.OrdinalIgnoreCase);
                if(mutationArgs.Count!=(patch?2:1))throw new Exception("Gebruik Patch(tabel, record, wijzigingen) of Remove(tabel, record).");
                if(engine.Eval(name) is not TableValue source)throw new Exception("Onbekende tabel.");
                bool insert=patch&&mutationArgs[0].Trim().Equals("Defaults("+name+")",StringComparison.OrdinalIgnoreCase);
                var target=insert?null:engine.Eval(mutationArgs[0]) as RecordValue;
                if(!insert&&target==null)throw new Exception("Record niet gevonden.");
                var changes=patch?engine.Eval(mutationArgs[1]) as RecordValue:null;
                if(patch&&changes==null)throw new Exception("Wijzigingen moeten een record zijn.");
                if(!insert && source.Rows.Count(row => row.IsValue && row.Value.ToExpression()==target!.ToExpression())>1) throw new Exception("Meerdere identieke records: kies een uniek record.");
                var rows=new List<string>();bool matched=false;RecordValue? updated=null;
                foreach(var row in source.Rows){
                  if(!row.IsValue)throw new Exception("Tabel bevat een ongeldig record.");
                  var record=row.Value;
                  if(!insert&&!matched&&record.ToExpression()==target!.ToExpression()){
                    matched=true;
                    if(patch){updated=engine.Eval("Patch("+record.ToExpression()+","+changes!.ToExpression()+")") as RecordValue;
                      if(updated==null)throw new Exception("Patch mislukt.");rows.Add(updated.ToExpression());}
                  }else rows.Add(record.ToExpression());
                }
                if(insert){updated=changes;rows.Add(changes!.ToExpression());}
                if(!insert&&!matched)throw new Exception("Record niet gevonden in tabel.");
                var next=engine.Eval(rows.Count==0?"FirstN("+name+",0)":"Table("+string.Join(",",rows)+")");
                if(next is not TableValue)throw new Exception("Ongeldige tabel na wijziging.");
                engine.UpdateVariable(name,next);last=patch?updated:next;continue;
              }
              var remove=System.Text.RegularExpressions.Regex.Match(statement,@"^\s*RemoveIf\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(.+)\)\s*$",System.Text.RegularExpressions.RegexOptions.IgnoreCase|System.Text.RegularExpressions.RegexOptions.Singleline);
              if(remove.Success) {
                var name=remove.Groups[1].Value;
                var remaining=engine.Eval("Filter("+name+",Not("+remove.Groups[2].Value+"))");
                if(remaining is not TableValue) throw new Exception("RemoveIf: ongeldige tabel of voorwaarde.");
                engine.UpdateVariable(name,remaining);last=remaining;continue;
              }
              var collect=System.Text.RegularExpressions.Regex.Match(statement,@"^\s*(ClearCollect|Collect)\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(.+)\)\s*$",System.Text.RegularExpressions.RegexOptions.IgnoreCase|System.Text.RegularExpressions.RegexOptions.Singleline);
              if(collect.Success) {
                var name=collect.Groups[2].Value;
                var items = new List<string>();
                TableValue? emptyTable = null;
                foreach (var argument in SplitStatements(collect.Groups[3].Value, ',')) {
                  var item = engine.Eval(argument);
                  if (item is ErrorValue itemError) throw new Exception(string.Join("; ", itemError.Errors));
                  if (item is TableValue itemTable) {
                    emptyTable ??= itemTable;
                    foreach (var row in itemTable.Rows) {
                      if (!row.IsValue) throw new Exception("Collect: tabel bevat een ongeldig record.");
                      items.Add(row.Value.ToExpression());
                    }
                  } else if (item is RecordValue recordItem) items.Add(recordItem.ToExpression());
                  else items.Add("{Value:"+item.ToExpression()+"}");
                }
                var incoming=items.Count == 0 && emptyTable != null ? emptyTable : engine.Eval(items.Count == 0 ? "FirstN(Table({Value:Blank()}),0)" : "Table("+string.Join(",",items)+")");
                if(incoming is not TableValue table) throw new Exception("Collect verwacht records of een tabel.");
                var expression=table.ToExpression();
                if(collect.Groups[1].Value.Equals("Collect",StringComparison.OrdinalIgnoreCase)){
                  var existing=engine.Eval(name);
                  if(existing is TableValue old) expression="Table("+old.ToExpression()+","+expression+")";
                  else if(existing is not ErrorValue) throw new Exception("Collect: de bestaande variabele is geen tabel.");
                }
                var merged=engine.Eval(expression);
                if(merged is not TableValue) throw new Exception("Collect: onverenigbare tabelstructuur.");
                engine.UpdateVariable(name,merged);last=merged;continue;
              }
              var context=System.Text.RegularExpressions.Regex.Match(statement,@"^\s*UpdateContext\s*\((.+)\)\s*$",System.Text.RegularExpressions.RegexOptions.IgnoreCase|System.Text.RegularExpressions.RegexOptions.Singleline);
              if(context.Success) {
                var record=engine.Eval(context.Groups[1].Value);
                if(record is not RecordValue fields) throw new Exception("UpdateContext verwacht een record.");
                foreach(var field in fields.Fields) engine.UpdateVariable(field.Name,field.Value);
                last=record; continue;
              }
            var set = System.Text.RegularExpressions.Regex.Match(statement, @"^\s*Set\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(.+)\)\s*;?\s*$", System.Text.RegularExpressions.RegexOptions.IgnoreCase | System.Text.RegularExpressions.RegexOptions.Singleline);
            if(set.Success) {
                var value = engine.Eval(set.Groups[2].Value);
                if(value is ErrorValue err) throw new Exception(string.Join("; ",err.Errors));
                engine.UpdateVariable(set.Groups[1].Value,value); last=value; continue;
            }
            last=engine.Eval(statement); if(last is ErrorValue failure) throw new Exception(string.Join("; ",failure.Errors));
            }
            Reply("OK",last==null?"":Display(last)); continue;
          }
        }
        var check = evaluator.Check(formula);
        if (!check.IsSuccess) { Reply("ERR",string.Join("; ",check.Errors)); continue; }
        var result = evaluator.Eval(formula);
        if (result is ErrorValue error) { Reply("ERR",string.Join("; ",error.Errors)); continue; }
        if (typed) { Reply("OK",result.Type.ToString()+"\t"+result.ToExpression()); continue; }
        Reply("OK",Display(result));
    }
    catch(Exception ex) { Reply("ERR",ex.Message); }
}
static void Reply(string status,string value) => Console.WriteLine(status+" "+Convert.ToBase64String(Encoding.UTF8.GetBytes(value)));

static List<string> SplitStatements(string source, char separator=';') {
    var parts = new List<string>();
    var stack = new Stack<char>();
    int start = 0;
    char quote = '\0';
    bool lineComment = false, blockComment = false;
    for (int i = 0; i < source.Length; i++) {
        char c = source[i];
        char next = i+1 < source.Length ? source[i+1] : '\0';
        if (lineComment) { if (c == '\n' || c == '\r') lineComment = false; continue; }
        if (blockComment) { if (c == '*' && next == '/') { blockComment = false; i++; } continue; }
        if (quote != '\0') {
            if (c == quote) { if (next == quote) i++; else quote = '\0'; }
            continue;
        }
        if (c == '/' && next == '/') { lineComment = true; i++; continue; }
        if (c == '/' && next == '*') { blockComment = true; i++; continue; }
        if (c == '"' || c == '\'') { quote = c; continue; }
        if (c is '(' or '{' or '[') stack.Push(c);
        if (c is ')' or '}' or ']') {
            char expected = c == ')' ? '(' : c == '}' ? '{' : '[';
            if (stack.Count == 0 || stack.Pop() != expected)
                throw new FormatException("Ongeldige haakjes: controleer de openings- en sluitingshaakjes.");
        }
        if (c == separator && stack.Count == 0) {
            var part = source[start..i].Trim();
            if (part.Length > 0) parts.Add(part);
            start = i+1;
        }
    }
    if (quote != '\0' || blockComment || stack.Count != 0)
        throw new FormatException("Onvolledige formule: controleer aanhalingstekens, opmerkingen en haakjes.");
    var tail = source[start..].Trim();
    if (tail.Length > 0) parts.Add(tail);
    return parts;
}

static RecalcEngine NewSession(){
    var e=new RecalcEngine();
    e.UpdateVariable("Products",e.Eval("Table({ID:1,Name:\"Laptop\",Price:900},{ID:2,Name:\"Mouse\",Price:25},{ID:3,Name:\"Keyboard\",Price:60})"));
    e.UpdateVariable("Owners",e.Eval("Table({ID:1,Naam:\"Alex\",OmgevingID:1},{ID:2,Naam:\"Sam\",OmgevingID:2})"));
    return e;
}

static string Display(FormulaValue value) => value switch {
    DecimalValue d => d.Value.ToString(CultureInfo.InvariantCulture),
    NumberValue n => n.Value.ToString("R",CultureInfo.InvariantCulture),
    StringValue s => s.Value,
    BooleanValue b => b.Value?"true":"false",
    _ => value.ToExpression()
};
