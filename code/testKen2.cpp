#include <bits/stdc++.h>
#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
#include <conio.h>
using namespace std;
using namespace std::chrono;
enum State{trong=1, DangCoKhach=2, DaDatTruoc=3};
class BanAn{
    private:
        int SoBan;
        State TrangThai; //trong=1, DangCoKhach=2, DaDatTruoc=3
    public:
};

class DonHang{
    private:
        float TongGiaTien;
        int IDDonHang;
    public:
};

class MonAn : public DonHang{
    private:
        int IDMon;
        string TenMon;
        long long GiaTien;
    public:
        void setIDMon(int IDMon){
            this->IDMon = IDMon;
        }
        void setTenMon(string TenMon){
            this->TenMon = TenMon;
        }
        void setGiaTien(long long GiaTien){
            this->GiaTien = GiaTien;
        }
        int getIDMon() const{
            return IDMon;
        }
        string getTenMon() const{
            return TenMon;
        }
        long long getGiaTien() const    {
            return GiaTien;
        }
};
string formatMoney(long long money) {
    string s = to_string(money);
    int n = s.length();
    // Chạy ngược từ cuối lên, cứ cách 3 số thì chèn một dấu chấm
    for (int i = n - 3; i > 0; i -= 3) {
        s.insert(i, ".");
    }
    return s;
}
void hienthiMenu(const vector<MonAn> &thucdon){
    system("cls");
    string pad = "                              "; 
    int total_width = 70; // Độ rộng của toàn bộ khung menu
    cout << pad << setfill('=') << setw(total_width) << "" << endl;
    cout << setfill(' '); 
    cout << pad << "|                           MENU NHA HANG                            |\n";
    cout << pad << setfill('=') << setw(total_width) << "" << endl;
    // Cụm "* KHAI VI " chiếm 10 ký tự, dấu "*" cuối chiếm 1 ô -> Cần (total_width - 11) dấu gạch ngang
    cout << "\n" << pad << "* KHAI VI " << setfill('-') << setw(total_width - 11) << "" << "*\n";

    cout << setfill('.'); // Bật dấu chấm cho món ăn
    // Cột tên món rộng 52, cột giá rộng 18. Tổng vừa khít 70 ô
    //Menu khai vị có ID từ 100 đến 199
    for(auto it = thucdon.begin(); it != thucdon.end(); it++){
        if(it->getIDMon() >= 100 && it->getIDMon() <= 199){
            cout << pad << left << setw(52) << "  [" + to_string(it->getIDMon()) + "] " + it->getTenMon() << right << setw(18) << formatMoney(it->getGiaTien()) + "d" << endl;
        }
    }
    //Menu món chính có ID từ 200 đến 299
    cout << setfill(' ');
    cout << "\n" << pad << "* MON CHINH " << setfill('-') << setw(total_width - 13) << "" << "*\n";
    cout << setfill('.');
    for(auto it = thucdon.begin(); it != thucdon.end(); it++){
        if(it->getIDMon() >= 200 && it->getIDMon() <= 299){
            cout << pad << left << setw(52) << "  [" + to_string(it->getIDMon()) + "] " + it->getTenMon() << right << setw(18) << formatMoney(it->getGiaTien()) + "d" << endl;
        }
    }
    //Menu tráng miệng có ID từ 300 đến 399
    cout << setfill(' ');
    cout << "\n" << pad << "* TRANG MIENG " << setfill('-') << setw(total_width - 15) << "" << "*\n";
    cout << setfill('.');
    for(auto it = thucdon.begin(); it != thucdon.end(); it++){
        if(it->getIDMon() >= 300 && it->getIDMon() <= 399){
            cout << pad << left << setw(52) << "  [" + to_string(it->getIDMon()) + "] " + it->getTenMon() << right << setw(18) << formatMoney(it->getGiaTien()) + "d" << endl;
        }
    }

    cout << setfill(' ');
    cout << "\n" << pad << "+" << setfill('-') << setw(total_width - 2) << "" << "+\n";
    cout << setfill(' '); // Reset mặc định hệ thống
}
void docfileMonAn(vector<MonAn> &thucdon){
    fstream doc; 
    int n;
    string temp, line;
    doc.open("D:\\GitHub\\PBL1\\ThucDon.txt", ios::in);
    if(doc.is_open()){
        cout <<"Da doc file Thuc Don thanh cong!" << endl;
        while(getline(doc,line)){
            stringstream ss(line);
            n = 0;
            string IDMon, TenMon, GiaTien;
            MonAn monan_temp;
            getline(ss, IDMon, '|');
            getline(ss, TenMon, '|');
            getline(ss, GiaTien);
            monan_temp.setIDMon(stoi(IDMon));
            monan_temp.setTenMon(TenMon);
            monan_temp.setGiaTien(stoll(GiaTien));
            thucdon.push_back(monan_temp);
        }
    }
    else{
        cout <<"Doc file khong thanh cong!" << endl;
    }
    doc.close();
}
void ghifileMonAn(vector<MonAn> &thucdon){
    int n = 1;
    string ten;
    long long gia;
    MonAn temp;
    fstream ghi;
    ghi.open("D:\\GitHub\\PBL1\\ThucDon.txt", ios::out);
    if(ghi.is_open()){
        cout <<"Da mo file Thuc Don thanh cong!" << endl;
        for(auto it = thucdon.begin(); it != thucdon.end(); it++){
            ghi << it->getIDMon() << "|" << it->getTenMon() << "|" << it->getGiaTien() << endl;
        }
        cout <<"Da ghi file Thuc Don thanh cong!" << endl;
    }
    else{
        cout <<"Ghi file khong thanh cong!" << endl;
    }
    ghi.close();
}
void quanlithucdon(vector<MonAn> &thucdon){
    int n = 1;
    string ten;
    long long gia;
    MonAn temp;
    int choice;
    cout <<"-------------------- Quan Li Thuc Don --------------------" << endl;
    cout << "  1. Them mon an" << endl;
    cout << "  2. Xoa mon an" << endl;
    cout << "  0. Thoat / Quay lai" << endl;
    cout << "Nhap lua chon: "; cin >> choice;
    while(choice != 0 && choice != 1 && choice != 2){
        cout << "Lua chon khong hop le. Vui long nhap lai!" << endl;
        cout << "Nhap lua chon: "; cin >> choice;
    }
    while(n != 0){
        switch(choice){
            case 1:{
                system("cls");
                cout <<"---------------- Them Mon An Vao Thuc Don ----------------" << endl;
                cout <<"-------------------- Chon Loai Mon An --------------------" << endl;
                cout <<"1. Khai vi" << endl;
                cout <<"2. Mon chinh" << endl;
                cout <<"3. Trang mieng" << endl;
                cout << setfill('-') << setw(58) << "-" << endl;
                cout <<"0. Huy / Quay lai" << endl;
                cout <<"Nhap lua chon: "; cin >> n;
                if (n == 0) break; // Thoát nếu người dùng bấm 0
                while (n < 1 || n > 3) {
                    cout << "Lua Chon Khong Hop Le. Vui Long Nhap Lai!" << endl;
                    cout <<"Neu Muon Huy / Quay Lai, Vui Long Nhap '0'!" << endl;
                    cout <<"Nhap lua chon: ";
                    cin >> n;
                    if(n == 0) break; // Thoát nếu người dùng bấm 0
                }
                if(n == 0) break;
                int min_bound = n * 100;
                int max_bound = min_bound + 99;
                int n_max = min_bound - 1;  
                for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                    if(it->getIDMon() > max_bound) break; // Nếu ID vượt quá giới hạn, dừng vòng lặp
                    else if(it->getIDMon() >= min_bound){
                            n_max = it->getIDMon();
                    }
                }
                temp.setIDMon(n_max + 1);
                cout <<"ID mon an moi se la: " << temp.getIDMon() << endl;
                cout <<"Nhap ten mon an: "; cin.ignore(); getline(cin, ten); temp.setTenMon(ten);
                cout <<"Nhap gia tien (Don vi: VND): "; cin >> gia; temp.setGiaTien(gia);
                
                bool check = false;
                
                for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                    if(it->getIDMon() > temp.getIDMon()){
                        thucdon.insert(it, temp);
                        check = true;
                        break;
                    }
                }
                if(check == false){
                    thucdon.push_back(temp);
                }
                ghifileMonAn(thucdon);
                cout << "------ Da Them Mon An Vao Thuc Don Thanh Cong! ------\n\n";
                cout <<"Ban Co Muon Tiep Tuc Them Mon An Vao Thuc Don Khong? (1. Co, 0. Khong): "; cin >> n;
                while(n != 0 && n != 1){
                    cout << "Lua Chon Khong Hop Le. Vui Long Nhap Lai!" << endl;
                    cout <<"Ban Co Muon Tiep Tuc Them Mon An Vao Thuc Don Khong? (1. Co, 0. Khong): "; cin >> n;
                }
                system("cls");
                break;
            }
            case 2:{
                system("cls");
                int id_xoa;
                cout <<"---------------- Xoa Mon An Khoi Thuc Don ----------------" << endl;
                hienthiMenu(thucdon);
                cout <<"Nhap ID mon an can xoa: "; cin >> id_xoa;
                bool check_xoa = false;
                for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                    if(it->getIDMon() == id_xoa){
                        thucdon.erase(it);
                        check_xoa = true;
                        cout << "------ Da xoa mon an khoi thuc don thanh cong! ------\n\n";
                        break;
                    }
                }
                if(check_xoa == false){
                    cout << "Khong tim thay mon an co ID vua nhap. Vui long kiem tra lai ID mon an!" << endl;
                }
                ghifileMonAn(thucdon);
                cout <<"Ban co muon tiep tuc xoa mon an khoi thuc don khong? (1. Co, 0. Khong): "; cin >> n;
                while(n != 0 && n != 1){
                    cout << "Lua chon khong hop le. Vui long nhap lai!" << endl;
                    cout <<"Ban co muon tiep tuc xoa mon an khoi thuc don khong? (1. Co, 0. Khong): "; cin >> n;
                }
                system("cls");
                break;
            }
        }
    }
}

int main(){
    vector<MonAn> thucdon;
    docfileMonAn(thucdon);
    quanlithucdon(thucdon);
    hienthiMenu(thucdon);
    system("pause");
    return 0;
}