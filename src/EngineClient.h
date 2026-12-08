#pragma once
#include <string>
struct EngineResult { bool ok=false; std::wstring text; };
EngineResult EvaluateFormula(const std::wstring& formula);
