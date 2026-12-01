#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "httplib.h"

using namespace std;

string format_number(double val) {
    ostringstream oss;
    oss << setprecision(10) << noshowpoint << val;
    return oss.str();
}

string build_page(const string& a_val = "", const string& b_val = "",
                   const string& op_val = "+", const string& result_html = "") {
    auto sel = [&](const string& op) {
        return (op_val == op) ? " selected" : "";
    };

    return R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>C++ Calculator</title>
  <style>
    * { box-sizing: border-box; font-family: system-ui, -apple-system, sans-serif; }
    body {
      margin: 0; min-height: 100vh; display: grid; place-items: center;
      background: #0f172a; color: #f8fafc; padding: 16px;
    }
    .card {
      width: 100%; max-width: 400px; background: #1e293b;
      border: 1px solid #334155; border-radius: 14px; padding: 24px;
      box-shadow: 0 20px 40px rgba(0,0,0,0.35);
    }
    h1 { margin: 0 0 18px; font-size: 1.35rem; text-align: center; }
    label { display: block; font-size: 0.9rem; color: #cbd5e1; margin-bottom: 6px; }
    input, select {
      width: 100%; padding: 10px 12px; margin-bottom: 14px;
      border-radius: 8px; border: 1px solid #475569;
      background: #0f172a; color: #f8fafc; font-size: 1rem;
    }
    button {
      width: 100%; padding: 11px; border: 0; border-radius: 8px;
      background: #2563eb; color: #fff; font-size: 1rem; font-weight: 600;
      cursor: pointer;
    }
    button:hover { background: #1d4ed8; }
    .result {
      margin-top: 18px; padding: 12px; border-radius: 8px;
      background: #0f172a; border: 1px solid #334155; text-align: center;
      font-size: 1.05rem;
    }
    .error { color: #f87171; border-color: #7f1d1d; background: #450a0a; }
  </style>
</head>
<body>
  <div class="card">
    <h1>C++ Calculator</h1>
    <form method="GET" action="/calc">
      <label for="a">First number</label>
      <input id="a" name="a" type="number" step="any" required value=")HTML" + a_val + R"HTML(" />

      <label for="op">Operation</label>
      <select id="op" name="op">
        <option value="+" )HTML" + sel("+") + R"HTML(>+</option>
        <option value="-" )HTML" + sel("-") + R"HTML(>-</option>
        <option value="*" )HTML" + sel("*") + R"HTML(*</option>
        <option value="/" )HTML" + sel("/") + R"HTML(/</option>
      </select>

      <label for="b">Second number</label>
      <input id="b" name="b" type="number" step="any" required value=")HTML" + b_val + R"HTML(" />

      <button type="submit">Calculate</button>
    </form>)HTML" + result_html + R"HTML(
  </div>
</body>
</html>)HTML";
}

int main() {
    httplib::Server svr;

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(build_page(), "text/html; charset=utf-8");
    });

    svr.Get("/calc", [](const httplib::Request& req, httplib::Response& res) {
        string a_str = req.has_param("a") ? req.get_param_value("a") : "";
        string b_str = req.has_param("b") ? req.get_param_value("b") : "";
        string op_str = req.has_param("op") ? req.get_param_value("op") : "+";

        char op = op_str.empty() ? '?' : op_str[0];
        double num1 = 0.0, num2 = 0.0;
        string result_html;

        try {
            size_t idx1 = 0, idx2 = 0;
            num1 = stod(a_str, &idx1);
            num2 = stod(b_str, &idx2);

            if (a_str.empty() || b_str.empty() || idx1 != a_str.size() || idx2 != b_str.size()) {
                throw invalid_argument("Invalid number");
            }

            switch (op) {
                case '+':
                    result_html = R"(<div class="result">Result: <strong>)" + format_number(num1 + num2) + R"(</strong></div>)";
                    break;
                case '-':
                    result_html = R"(<div class="result">Result: <strong>)" + format_number(num1 - num2) + R"(</strong></div>)";
                    break;
                case '*':
                    result_html = R"(<div class="result">Result: <strong>)" + format_number(num1 * num2) + R"(</strong></div>)";
                    break;
                case '/':
                    if (num2 != 0.0) {
                        result_html = R"(<div class="result">Result: <strong>)" + format_number(num1 / num2) + R"(</strong></div>)";
                    } else {
                        result_html = R"(<div class="result error">Error: Division by zero!</div>)";
                    }
                    break;
                default:
                    result_html = R"(<div class="result error">Invalid operation!</div>)";
                    break;
            }
        } catch (...) {
            result_html = R"(<div class="result error">Please enter valid numbers.</div>)";
        }

        res.set_content(build_page(a_str, b_str, string(1, op), result_html), "text/html; charset=utf-8");
    });

    cout << "Server running on http://0.0.0.0:8080" << endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}