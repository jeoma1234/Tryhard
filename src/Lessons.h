#pragma once
#include <string>
#include <vector>
struct Lesson {std::wstring title,theory,tip,task,answer;};
const std::vector<Lesson>& Lessons();
