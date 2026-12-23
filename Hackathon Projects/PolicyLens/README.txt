POLICYLENS - POLICY EVALUATION & DECISION SUPPORT
=================================================

1. REQUIREMENTS
---------------
- GCC compiler
- Standard C library
- Linux, Windows, or another platform with a C compiler
- No third-party libraries required

2. PROJECT STRUCTURE
--------------------
src/       C source and header files
data/      Applicant and policy records
reports/   Generated evaluation reports

3. COMPILE ON LINUX (LINUX MINT)
--------------------------------
Open Terminal inside the PolicyLens folder and run:

gcc -std=c11 -Wall -Wextra -pedantic src/main.c src/common.c src/applicant.c src/policy.c src/evaluation.c src/reports.c -o policylens

Run it with:

./policylens

4. COMPILE ON WINDOWS (GCC / MinGW)
-----------------------------------
Open Command Prompt inside the PolicyLens folder and run:

gcc -std=c11 -Wall -Wextra -pedantic src/main.c src/common.c src/applicant.c src/policy.c src/evaluation.c src/reports.c -o policylens.exe

Run it with:

policylens.exe

5. IMPORTANT RUNNING RULE
-------------------------
Run the executable from the main PolicyLens folder, not from src/.
The program uses relative paths:
- data/applicants.txt
- data/policies.txt
- reports/evaluation_reports.txt

Keep the data and reports folders beside the executable.

6. POLICY RULES
---------------
A policy is defined in data/policies.txt in this format:

ID|Policy Name|Minimum Age|Maximum Income|Minimum Score

The income rule is strictly BELOW the maximum income.
For example, if the maximum income is 300000, an income of exactly
300000 does not pass that condition.

7. APPLICANT DATA
----------------
Applicant records are stored in data/applicants.txt.
A blank/missing field is stored with a presence flag, so a genuine
zero value is not confused with missing information.

8. EVALUATION LOGIC
-------------------
- If any known condition fails: NOT ELIGIBLE.
- If no known condition fails, but at least one field is missing:
  INCOMPLETE.
- If all conditions pass: ELIGIBLE.

This makes a definite failure take priority over missing information.
The program also displays the reason for each individual condition.

9. WHAT-IF ANALYSIS
-------------------
What-if analysis evaluates temporary values in memory.
It does not overwrite the saved applicant record.

10. REPORTS
-----------
Generated reports are appended to:
reports/evaluation_reports.txt

11. DEMONSTRATION SUGGESTION
----------------------------
- Show the dashboard.
- Evaluate Rahul Sharma under Student Support Grant.
- Evaluate Priya Verma to show an age-based rejection.
- Evaluate Aman Khan to show incomplete information.
- Run what-if analysis for Aman by entering the missing details.
- Generate and open a report.

12. LIMITATIONS / SCOPE
----------------------
This is a rule-based demonstration project. It does not connect to
government databases, verify documents, or make legally binding
eligibility decisions. The sample policy rules and records are
demonstration data and must not be presented as official government
scheme criteria.
