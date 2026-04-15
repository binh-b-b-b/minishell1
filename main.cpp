// g++ -o myShell main.cpp
#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <unistd.h>
#include <sys/wait.h>

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define GREEN   "\033[32m"
#define BLUE    "\033[34m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define RED     "\033[31m"

using namespace std;


struct Process {
    pid_t pid;             
    string command;         
    bool isBackground;     
    int status;  //0 chay 1 dung  2 thoat  
};

vector<Process> processList;

void update_proc(pid_t target_id, int new_status)
{
    for(auto &p : processList)
    {
        if(p.pid==target_id){
            if(p.status== new_status ) {
                if(new_status==0 ) cout<<"tien trinh "<<p.command<< " dang chay tu truoc"<<endl;
                if(new_status==1) cout<<"tien trinh "<<p.command<< " dang dung tu truoc"<<endl;
                if(new_status==2) cout<<"tien trinh "<<p.command<< " da thoat tu truoc"<<endl;
                return;
            }
            p.status= new_status;
            if(new_status==0 ) cout<<"tien trinh "<<p.command<< " da chay tro lai"<<endl;
            if(new_status==1) cout<<"tien trinh "<<p.command<< " da duoc tam dung"<<endl;
            if(new_status==2) cout<<"tien trinh "<<p.command<< " da duoc thoat"<<endl;
            return;
        }
    }
    cout<<"khong tim thay tien trinh " <<target_id<<endl;
    return;
}

void display_time() {
    time_t rawtime;
    time(&rawtime);
    struct tm *timeinfo = localtime(&rawtime);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M:%S", timeinfo);
    cout << "Thoi gian hien tai: " << buffer << endl;
}

void print_banner() {
    cout << BOLD << CYAN <<R"(
            ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣤⣤⣤⣤
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⣿⣿⣿
        ⠀⠀⠀⠀⠐⢦⡄⠀⠀⠀⠀⠀⠀⠀⠠⡀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⣿
        ⠀⠀⠀⠀⠀⠀⢿⣤⠀⠀⠀⠀⠀⠀⠀⠂⠀⡀⠄⠀⠀⠀⠀⢸⣿⣿⣿⣿
        ⠱⡆⣀⣀⣀⣀⣰⣿⣷⣀⡀⠀⠀⠀⡄⠀⠀⢠⠃⠀⠀⠀⠀⢸⣿⣿⣿⣿
        ⢴⠋⠉⠉⠉ ⠉⣿⣿⠛⠈⠁⠈⠀⠀⠈⠂⠀⣴⡏⠀⠀⠀⢸⣿⣿⣿⣿
        ⠀⠀⠀⠀   ⣿⠘⠀⠀⠀⠀⠀⠀⣄⣠⢴⡹⡏⠀⠀⠀⢸⣿⣿⣿⣿
        ⠀⠀⠀⠀⠀⠀⠏⠀⠀⠀⠀⠀⠀⢀⣿⣿⡤⢿⡗⠀⠀⠀⠀⢸⣿⣿⣿⣿
        ⠀⠀⠀⠀⠀⠀⠀⠀⢀⡀⣤⡨⣡⣴⣿⣿⣷⣿⣏⢄⡐⠀⠀⣿⣿⣿⣿⣿
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⡨⢥⡖⠱⢈⡏⣙⡉⣁⠠⠀⠀⠿⠿⠿⠿⠿
        ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠈ ⠀ ⠀⠀⠀⠀⠀⠀⠀⠀
    )";
    cout << GREEN << "chac la chay tren macOS/Codespaces XD" << RESET << endl;
    cout << "Go " << BOLD << WHITE << "'help'" << RESET << " de xem cac lenh ho tro." << endl << endl;
}

int main() {
    string input;
    print_banner();

    while (true) {
        int status;
        pid_t return_pid;
        while ((return_pid = waitpid(-1, &status, WNOHANG)) > 0) { 
            // lay id cua tien trinh con bat ki vua ket thuc/ thay doi trang thai
            for (auto& p : processList) {
                if (p.pid == return_pid) { // thoat tien trinh con tim duoc 
                    p.status = 2; 
                }
            }
        }

        cout << BOLD << GREEN << "9-11 shell XD" << RESET << ":" << BOLD << BLUE << "~" << RESET << "$ ";
        
        if (!getline(cin, input)) break; // Đọc cả dòng input
        if (input.empty()) continue;

        //parser
        vector<string> tokens;
        string temp;
        stringstream ss(input); //tach input 
        while (ss >> temp) {
            tokens.push_back(temp);
        }
        if (tokens.empty()) continue;

        //Xử lý lệnh nội bộ
        if (tokens[0] == "exit") {
            break;
        } else if (tokens[0] == "time") {
            display_time();
            continue;
        } else if (tokens[0] == "help") {
            cout << "command\t\tchuc nang" << endl;
            cout << "--------------------------------------------------------" << endl;
            cout << "exit\t\tthoat chuong trinh"<< endl;
            cout << "time\t\tthoi gian hien tai"<< endl;
            cout << "list\t\tprint list cac tien trinh"<< endl;
            cout << "kill <pid>\t\tthoat tien trinh"<< endl;
            cout << "stop <pid>\t\ttam dung tien trinh"<< endl;
            cout << "resume <pid>\t\ttiep tuc tien trinh"<< endl;
            cout << "clear list\t\txoa cac tien trinh da dungtrong list"<<endl;
            cout << "[cac lenh he thong...]"<< endl;
            continue;
        } else if (tokens[0] == "list") {
            cout << "list cac tien trinh"<<endl;
            cout << BOLD << WHITE << "PID\t\tCommand\t\tType\t\tStatus" << RESET << endl;
            cout << "--------------------------------------------------------" << endl;
            
            for (const auto& p : processList) {
                cout << p.pid << "\t\t" << p.command << "\t\t" 
                     << (p.isBackground ? "BG" : "FG") << "\t\t";
                
                if (p.status == 0) cout << GREEN << "Running" << RESET << endl;
                else if (p.status == 1) cout << YELLOW << "Stopped" << RESET << endl;
                else cout << RED << "Exited" << RESET << endl;
            }
            continue;
        } else if (tokens[0]== "kill") 
        {
            pid_t pid = stoi(tokens[1]);
            if (kill(pid, SIGKILL) == 0) update_proc(pid, 2);
            else perror("loi khi kill");
            continue;
        } else if (tokens[0]== "stop") 
        {
            pid_t pid = stoi(tokens[1]);
            if (kill(pid, SIGSTOP) == 0) update_proc(pid, 1);
            else perror("loi khi stop");
            continue;
        } else if (tokens[0]== "resume") 
        {
            pid_t pid = stoi(tokens[1]);
            if (kill(pid, SIGCONT) == 0) update_proc(pid, 0);
            else perror("loi khi resume");
            continue;
        } else if (tokens[0] == "clearlist") {
        
        processList.erase(
            remove_if(processList.begin(), processList.end(),
                [](const Process& p) {
                    return p.status == 2; 
                }),
            processList.end()
        );
        cout << GREEN << "Da don dep danh sach cac tien trinh da thoat." << RESET << endl;
        continue;
    }

        bool bg = false;
        if(tokens.back() == "&") {
            bg= true;
            tokens.pop_back();
        }
        //Chuyển đổi vector<string> sang char** để dùng cho execvp
        vector<char*> args;
        for (const auto& s : tokens) {
            args.push_back(const_cast<char*>(s.c_str()));
        }
        args.push_back(nullptr); 

        //Thực thi tiến trình
        pid_t pid = fork(); //tra ve 0 cho tt con, >0 cho tt cha 
        if (pid == 0) {
            // Tiến trình con
            if (execvp(args[0], args.data()) == -1) {
                perror("Loi thuc thi");
            }
            exit(EXIT_FAILURE);
        } else if (pid < 0) {
            perror("Loi fork");
        } else {
            // Tiến trình cha
            Process newProc;
            newProc.pid = pid;
            newProc.command = tokens[0];
            newProc.isBackground = bg;
            newProc.status = 0; // Đang chạy
            processList.push_back(newProc);
            
            
            if (!bg) {
                // Nếu là Foreground: Đợi cho đến khi con xong
                waitpid(pid, NULL, 0);
            } else {
                // Nếu là Background: Không đợi, in thông báo ra màn hình
                cout << "[+] Chay ngam voi PID: " << pid << endl;
            }
        }
    }

    return 0;
}