Name: Talise Baker-Matsuoka
ID: 7755662598
Email: bakermat@usc.edu

Basic program details:
Uses strassen method but determines some cutoff value 2^h where it uses the naive approach
for the rest of the multiplication. 
I decided to plot in python since I took TAC 116 and we learned how to do that and I think it is more convenient than another method for me personally. 
I generate the file using the c++ code file 7755662598lab3_extracredit.cpp. 


How to run: 
$ g++ 7755662598lab3_extracredit.cpp -o ec.out
$ ./ec.out
(there now should be a file called cutoff_time.txt if you type "ls")
$ python3 7755662598extracredit.py