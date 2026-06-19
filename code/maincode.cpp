#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
#include <thread>
#include <conio.h>
#include <sstream> //để dùng stringstream
#include <iomanip>  // Bắt buộc phải có cái này cho setw, setfill
#include <cstdlib>  // Cho lệnh system("cls")
#include <algorithm> // Cho hàm sort
using namespace std;
using namespace std::chrono;

const string RESET = "\033[0m"; // Màu mặc định của hệ thống
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string PAD = "                              "; // 30 khoảng trắng để canh giữa
const string LINE = "+--------------------------------------------------------------------+"; // Khung chuẩn 70 chars
const string DASH = "----------------------------------------------------------------------";

enum Kieugioitinh{Nam = 1, Nu = 2};
string nhapMK() {
    char ch;
    string password = "";
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (password.length() > 0) {
                password.pop_back(); 
                cout << "\b \b";
            }
        } else {
            password += ch;
            cout << "*";
        }
    }
    cout << endl; 
    return password;
}

class people{
    protected:
        string ten;
        int tuoi;
        long long uID;
        Kieugioitinh gioitinh;
        string password;
        string phone;
    public:
        void changeMK(string mk){
            password = mk;
        }
        void setten(string ten){
            this-> ten = ten;
        }
        void settuoi(int tuoi){
            this-> tuoi = tuoi;
        }
        void setuID(long long uID){
            this-> uID = uID;
        }
        void setgioitinh(Kieugioitinh gioitinh){
            this-> gioitinh = gioitinh;
        }
        void setphone(string phone){
            this-> phone = phone;
        }
        string getTen(){
            return ten;
        }
        int getTuoi(){
            return tuoi;
        }
        long long getuID(){
            return uID;
        }
        Kieugioitinh getGioitinh(){
            return gioitinh;
        }
        string getPhone(){
            return phone;
        }
        string getMK(){
            return password;
        }
        bool checkMK(string mk){
            return password == mk;
        }
        virtual void thongtin(){
            cout << PAD << left << setw(30) << "1. Ho va Ten: " << ten << endl;
            cout << PAD << left << setw(30) << "2. Tuoi: " << tuoi << endl;
            cout << PAD << left << setw(30) << "3. uID: " << uID << endl;
            cout << PAD << left << setw(30) << "4. Gioi tinh: ";
            if(gioitinh == Nam){
                cout <<"Nam" << endl;
            }
            else cout <<"Nu" << endl;
            cout << PAD << left << setw(30) << "5. So dien thoai: " << phone << endl;
        }
        virtual void hienThiVaiTro() = 0; // tính trừu tượng
        void doimatkhau(){
            cout << PAD << LINE << endl;
            cout << PAD << "|                            DOI MAT KHAU                            |\n";
            cout << PAD << LINE << endl;
            string mk;
            int k;
            cout << PAD << "Ban co chac chan muon doi mat khau khong? (1.Dong y, 2.Khong): "; 
            do{
                cin >> k;
                cin.ignore();
                if(k == 1){
                    int n = 3;
                    cout << PAD << "Nhap mat khau cu cua ban: "; mk = nhapMK();
                    while(mk != this->getMK()){
                        n -= 1;
                        if(n <= 0){
                            int thoi_gian_khoa = 10;
                            cout << PAD << RED << "Ban da nhap sai qua nhieu lan" << RESET << endl;
                            for(int i = thoi_gian_khoa; i > 0; i--){
                                cout <<"\r" << PAD << "Vui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            n = 2;
                            cout <<"\n" << PAD << "Da het thoi gian khoa. (Nhap '0' de thoat) | Nhap lai MK: ";
                            getline(cin,mk);
                            if(mk == "0") return;
                        }
                        cout << PAD << "Sai mat khau! Vui long nhap lai (ban con " << n << " lan thu): ";
                        getline(cin, mk); // Fix lỗi trôi lệnh ở đây
                    }
                    string mkmoi, mkxacnhan;
                    cout << PAD << "Nhap mat khau moi: "; mkmoi = nhapMK();
                    cout << PAD << "Xac nhan lai mat khau moi: "; mkxacnhan = nhapMK();
                    if(mkmoi == mkxacnhan){
                        changeMK(mkxacnhan);
                    }
                    else{
                        while(mkmoi != mkxacnhan){
                            cout << PAD << RED << "Mat khau khong khop. Vui long nhap lai!!!" << RESET << endl;
                            cout << PAD << "Nhap mat khau moi: "; mkmoi = nhapMK();
                            cout << PAD << "Xac nhan lai mat khau moi: "; mkxacnhan = nhapMK();
                        }
                        changeMK(mkxacnhan); // Vá lỗi vòng lặp while xong không gán mật khẩu
                    }
                    cout << PAD << GREEN << "------------------- DOI MAT KHAU THANH CONG ------------------" << RESET <<endl;
                }
                else if(k == 2){
                    return;
                }
                else{
                    cout << PAD << RED << "Thao tac khong hop le. Vui long nhap lai (1.Dong y, 2.Khong): " << RESET;
                }
            }while(k != 1 && k != 2);
        }
};

class KhachHang : public people{
    private:
        int diem;
    public:
        int getDiem(){
            return diem;
        }
        friend istream& operator >>(istream&, KhachHang& khac);
        KhachHang& operator =(const KhachHang& kh1){
            ten = kh1.ten;
            tuoi = kh1.tuoi;
            uID = kh1.uID;
            gioitinh = kh1.gioitinh;
            phone = kh1.phone;
            diem = kh1.diem;
            return *this;
        }
        void hienThiVaiTro() override {
            cout << "Vai tro: Khach Hang" << endl;
        }
        void thongtin() override{
            people::thongtin();
            cout << PAD << left << setw(30) << "6. So diem tich luy: " << diem << endl;
        }
};

class NhanVien : public people{
    private:
        float LuongCoBan;
    public:
        friend istream& operator >>(istream&, NhanVien& khac);
        NhanVien& operator =(const NhanVien& kh1){
            ten = kh1.ten;
            tuoi = kh1.tuoi;
            uID = kh1.uID;
            gioitinh = kh1.gioitinh;
            phone = kh1.phone;
            LuongCoBan = kh1.LuongCoBan;
            return *this;
        }
        void hienThiVaiTro() override {
            cout << "Vai tro: Nhan Vien" << endl;
        }
        void thongtin() override{
            people::thongtin();
            cout << PAD << left << setw(30) <<"6. Luong co ban: " << LuongCoBan << endl;
        }
};

class QuanLy : public people{
    private:
        float LuongCung;
    public:
        friend istream& operator >>(istream&, QuanLy& khac);
        QuanLy& operator =(const QuanLy& kh1){
            ten = kh1.ten;
            tuoi = kh1.tuoi;
            uID = kh1.uID;
            gioitinh = kh1.gioitinh;
            phone = kh1.phone;
            LuongCung = kh1.LuongCung;
            return *this;
        }
        void hienThiVaiTro() override {
            cout << "Vai tro: Quan Ly" << endl;
        }
        void thongtin() override{
            people::thongtin();
            cout << PAD << left << setw(30) << "6. Luong cung: " << LuongCung << endl;
        }
};
istream& operator >>(istream& in, KhachHang& khac){
    cout <<"Nhap ho va ten: "; in >> khac.ten;
    cout <<"Nhap tuoi: "; in >> khac.tuoi;
    cout <<"Nhap uID: "; in >> khac.uID;
    int n;
    cout <<"Nhap gioi tinh: (1. Nam, 2. Nu)"; in >> n;
    khac.setgioitinh(Kieugioitinh(n));
    cout <<"Nhap SDT: "; in >> khac.phone;
    return in;
}
istream& operator >>(istream& in, NhanVien& khac){
    cout <<"Nhap ho va ten: "; in >> khac.ten;
    cout <<"Nhap tuoi: "; in >> khac.tuoi;
    cout <<"Nhap uID: "; in >> khac.uID;
    int n;
    cout <<"Nhap gioi tinh: (1. Nam, 2. Nu)"; in >> n;
    khac.setgioitinh(Kieugioitinh(n));
    cout <<"Nhap SDT: "; in >> khac.phone;
    cout <<"Nhap luong co ban: "; in >> khac.LuongCoBan;
    return in;
}
istream& operator >>(istream& in, QuanLy& khac){
    cout <<"Nhap ho va ten: "; in >> khac.ten;
    cout <<"Nhap tuoi: "; in >> khac.tuoi;
    cout <<"Nhap uID: "; in >> khac.uID;
    int n;
    cout <<"Nhap gioi tinh: (1. Nam, 2. Nu)"; in >> n;
    khac.setgioitinh(Kieugioitinh(n));
    cout <<"Nhap SDT: "; in >> khac.phone;
    cout <<"Nhap luong cung: "; in >> khac.LuongCung;
    return in;
}


class MonAn{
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
        long long getGiaTien() const{
            return GiaTien;
        }
};

class DonHang{
    private:
        float TongGiaTien;
        int IDDonHang;
        vector<MonAn> danhsachMonAn;
    public:
        DonHang(){
            TongGiaTien=0;
            IDDonHang=0;
        }
        void themMon(const MonAn& mon) {
            danhsachMonAn.push_back(mon);
            TongGiaTien += mon.getGiaTien();
        }
        long long getTongGiaTien() {
            return TongGiaTien;
        }
        vector<MonAn> getDanhsachMonAn() {
            return danhsachMonAn;
        }
        void xoaDonHang() {
            danhsachMonAn.clear();
            TongGiaTien = 0;
        }
};

enum State{Trong=1, DangCoKhach=2, BAOTRI=3};
struct ThongTinDatBan{
    string TenKhachHang;
    string GioDatBan;
    string SDT;
};

class BanAn{
    private:
        int SoBan;
        int SucChua;
        State TrangThai; //Trong=1, DangCoKhach=2, BaoTri
        vector<ThongTinDatBan> dsGioDat;
        DonHang DHhientai;
    public:
        int getSoBan(){
            return SoBan;
        }
        State getTrangThai(){
            return TrangThai;
        }
        void setSoBan(int SoBan){
            this->SoBan = SoBan;
        }
        void setTrangThai(State TrangThai){
            this->TrangThai = TrangThai;
        }
        vector<ThongTinDatBan>& getdsGioDat(){
            return dsGioDat;
        }
        void themKhachDatTruoc(ThongTinDatBan &khach_temp){
            dsGioDat.push_back(khach_temp);
        }
        int getSucChua(){
            return SucChua;
        }
        void setSucChua(int SucChua){
            this-> SucChua = SucChua;
        }
        DonHang getDonHang() {
            return DHhientai;
        }
        void goiMonChoBan(const MonAn& mon) {
            DHhientai.themMon(mon);
        }
        void donBan() {
            TrangThai = (State)1;       
            DHhientai.xoaDonHang();  
        }
};

long long dangnhap(vector<KhachHang> khachhang, vector<NhanVien> nhanvien, vector<QuanLy> quanly){
    system("cls");
    cout << PAD << LINE << endl;
    cout << PAD << "|                              DANG NHAP                             |\n";
    cout << PAD << LINE << endl;
    long long id;
    string pw;
    int n = 0;
    int k = 3;
    do{
        if(n >= 1){
            cout << PAD << RED << "Thong tin khong chinh xac!!! Moi ban nhap lai:" << RESET << endl;
        }
        cout << PAD << "Moi ban nhap ID nguoi dung (Nhap '0' de thoat): "; cin >> id;
        if(id == 0) return 0;
        
        cin.ignore(10000, '\n');
        cout << PAD << "Moi ban nhap mat khau: "; pw = nhapMK();
        //Nhân viên
        if(id >= 200000 && id <= 299999){
            for(int i = 0; i < nhanvien.size(); i++){
                if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == true){
                    
                    // --- ĐOẠN CODE DỌN RÁC SAU TÊN CỰC DỄ HIỂU ---
                    string ten = nhanvien[i].getTen();
                    while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                        ten.pop_back(); // Cắt bỏ từng ký tự rác ở đuôi
                    }
                    cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                    // ---------------------------------------------
                    
                    cout << PAD; system("pause");
                    return id;
                }
                else if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == false){
                    while(nhanvien[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout << PAD << RED << "Ban da nhap sai qua nhieu lan" << RESET << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\r" << PAD << "Vui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\n" << PAD << "Da het thoi gian khoa. (Nhap '0' de thoat) | Nhap lai MK: ";
                            pw = nhapMK();
                            if(pw == "0") return 0;
                            else if(nhanvien[i].checkMK(pw) == true){
                                string ten = nhanvien[i].getTen();
                                while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                                    ten.pop_back();
                                }
                                cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                                cout << PAD; system("pause");
                                return id;
                            }
                        }
                        cout << PAD << RED << "Sai mat khau!!! Ban chi con " << k <<" lan thu!!!" << RESET << endl;
                        cout << PAD << "Moi ban nhap lai mat khau: "; pw = nhapMK();
                    }
                    string ten = nhanvien[i].getTen();
                    while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                        ten.pop_back();
                    }
                    cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                    cout << PAD; system("pause");
                    return id;
                }
            }
        }
        //Quản lý
        else if(id >= 100000 && id <= 199999){
            for(int i = 0; i < quanly.size(); i++){
                if(id == quanly[i].getuID() && quanly[i].checkMK(pw)){
                    string ten = quanly[i].getTen();
                    while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                        ten.pop_back();
                    }
                    cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                    cout << PAD; system("pause");
                    return id;
                }
                else if(id == quanly[i].getuID() && quanly[i].checkMK(pw) == false){
                    while(quanly[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout << PAD << RED << "Ban da nhap sai qua nhieu lan" << RESET << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\r" << PAD << "Vui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\n" << PAD << "Da het thoi gian khoa. (Nhap '0' de thoat) | Nhap lai MK: ";
                            pw = nhapMK();
                            if(pw == "0") return 0;
                            else if(quanly[i].checkMK(pw) == true){
                                string ten = quanly[i].getTen();
                                while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                                    ten.pop_back();
                                }
                                cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                                cout << PAD; system("pause");
                                return id;
                            }
                        }
                        cout << PAD << RED << "Sai mat khau!!! Ban chi con " << k <<" lan thu!!!" << RESET << endl;
                        cout << PAD << "Moi ban nhap lai mat khau: "; pw = nhapMK();
                    }
                    string ten = quanly[i].getTen();
                    while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                        ten.pop_back();
                    }
                    cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                    cout << PAD; system("pause");
                    return id;
                }
            }
        }
        //Khách hàng
        else if(id >= 300000){
            for(int i = 0; i < khachhang.size(); i++){
                if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw)){
                    string ten = khachhang[i].getTen();
                    while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                        ten.pop_back();
                    }
                    cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                    cout << PAD; system("pause");
                    return id;
                }
                else if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw) == false){
                    while(khachhang[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout << PAD << RED << "Ban da nhap sai qua nhieu lan" << RESET << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\r" << PAD << "Vui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\n" << PAD << "Da het thoi gian khoa. (Nhap '0' de thoat) | Nhap lai MK: ";
                            pw = nhapMK();
                            if(pw == "0") return 0;
                            else if(khachhang[i].checkMK(pw) == true){
                                string ten = khachhang[i].getTen();
                                while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                                    ten.pop_back();
                                }
                                cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                                cout << PAD; system("pause");
                                return id;
                            }
                        }
                        cout << PAD << RED << "Sai mat khau!!! Ban chi con " << k <<" lan thu!!!" << RESET << endl;
                        cout << PAD << "Moi ban nhap lai mat khau: "; pw = nhapMK();
                    }
                    string ten = khachhang[i].getTen();
                    while (!ten.empty() && (ten.back() == ' ' || ten.back() == '\r' || ten.back() == '\n')) {
                        ten.pop_back();
                    }
                    cout << PAD << GREEN << "------------------- Chao " << ten << " -------------------" << RESET << endl;
                    cout << PAD; system("pause");
                    return id;
                }
            }
        }
        n++;
    }while(n >= 1);
    return 0;
}

bool ghifileKHACHHANG(KhachHang &kh){
    ifstream in;
    ofstream out;
    out.open("khachhang.txt", ios::app);
    if(out.is_open()){
        out<<kh.getuID() <<"|"<<kh.getTen()<<"|"<<kh.getTuoi()<<"|"<<kh.getGioitinh()<<"|"<<kh.getMK()<<"|"<<kh.getPhone()<<"|";
        out<<endl;
        out.close();
    } else {
        return false;
    }
    return true;
}

bool ghifileNHANVIEN(NhanVien &nv){
    ifstream in;
    ofstream out;
    out.open("nhanvien.txt", ios::app);
    if(out.is_open()){
    out<<nv.getuID() <<"|"<<nv.getTen()<<"|"<<nv.getTuoi()<<"|"<<nv.getGioitinh()<<"|"<<nv.getMK()<<"|"<<nv.getPhone()<<"|";
        out<<endl;
        out.close();
    } else {
        return false;
    }
    return true;
}

bool ghifileQUANLY(QuanLy &ql){
    ifstream in;
    ofstream out;
    out.open("quanly.txt", ios::app);
    if(out.is_open()){
        out<<ql.getuID() <<"|"<<ql.getTen()<<"|"<<ql.getTuoi()<<"|"<<ql.getGioitinh()<<"|"<<ql.getMK()<<"|"<<ql.getPhone()<<"|";
        out<<endl;
        out.close();
    } else {
        return false;
    }
    return true;
}

long long dangky(vector<KhachHang> &kh, vector<NhanVien> &nv, vector<QuanLy> &ql){
    cout << PAD << LINE << endl;
    cout << PAD << "|                              DANG KY                               |\n";
    cout << PAD << "|                    Ban muon dang ky tai khoan:                     |\n";
    cout << PAD << "|                           1. Khach hang                            |\n";
    cout << PAD << "|                           2. Nhan vien                             |\n";
    cout << PAD << "|                           3. Quan ly                               |\n";
    cout << PAD << "|                           0. Thoat / Quay lai                      |\n";
    cout << PAD << LINE << endl;
    int k; string mk;
    do
    {
        cout << PAD << "NHAP LUA CHON CUA BAN (0-3): ";
        cin>>k; 
    }while(k!=0 && k!=1 && k!=2 && k!=3);
    if(k==0) return 0; // Lệnh thoát về menu
    
    if(k==1){
        KhachHang kh_temp;
        if(kh.size() == 0) {
            long long t = 300000;
            kh_temp.setuID(t);
        } else if(kh.size() != 0) {
            long long t= kh[kh.size()-1].getuID() + 1;
            kh_temp.setuID(t);
        }
        cout<< PAD << "0.ID dang nhap cua ban la: " << GREEN << kh_temp.getuID() << RESET << endl;
        cin.ignore();
        cout<< PAD <<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); kh_temp.setten(a);
        cout<< PAD <<"2.Nhap tuoi: "; int b;
        cin >> b; kh_temp.settuoi(b);
        cout<< PAD <<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; kh_temp.setgioitinh((Kieugioitinh)c);
        cout<< PAD <<"4.Nhap SDT: ";string d;
        cin >> d; kh_temp.setphone(d); cin.ignore();
        cout<< PAD <<"5.Nhap mat khau: ";
        mk = nhapMK();
        string mk_xacnhan;
        cout << PAD <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        while(mk != mk_xacnhan){
            cout << PAD << RED <<"Mat khau khong trung khop! Vui long nhap lai: " << RESET; mk = nhapMK();
            cout << PAD <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        }
        kh_temp.changeMK(mk_xacnhan);
        cout<< PAD << GREEN <<"------ Ban dang ki tai khoan khach hang thanh cong ------\n" << RESET;
        ghifileKHACHHANG(kh_temp);
        kh.push_back(kh_temp);
        return kh_temp.getuID();
    }
    if(k==2){
        NhanVien nv_temp;
        bool check = false;
        int n = 0;
        do{
            cout << PAD <<"Vui long nhap ma xac thuc (nhap '0' de thoat): "; string maxacthuc;
            maxacthuc = nhapMK();
            if(maxacthuc == "NV2026"){
                check = true;
            }
            else if(maxacthuc == "0"){
                cout << PAD << RED <<"Dang ky that bai." << RESET << endl;
                return 0;
            }
            else{
                cout << PAD << RED <<"Ma xac thuc khong chinh xac!!! Vui long nhap lai." << RESET << endl;
                n++;
                cout << PAD <<"Ban chi con " << 3 - n << " lan thu!!!" << endl;
                if(n >= 3){
                    int thoi_gian_khoa = 10;
                    cout << PAD << RED <<"Ban da nhap sai qua nhieu lan" << RESET << endl;
                    for(int i = thoi_gian_khoa; i >= 0; i--){
                        cout <<"\r" << PAD <<"Vui long thu lai sau: " << i << " giay..." << flush;
                        this_thread::sleep_for(seconds(1));
                    }
                    n = 0;
                }
            }
        }while(check == false);
        if(nv.size() == 0) {
            long long t = 200000;
            nv_temp.setuID(t);
        } else if(nv.size() != 0) {
            long long t= nv[nv.size()-1].getuID() + 1;
            nv_temp.setuID(t);
        }
        cout<< PAD <<"0.ID dang nhap cua ban la: " << GREEN << nv_temp.getuID() << RESET << endl;
        cin.ignore();
        cout<< PAD <<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); nv_temp.setten(a);
        cout<< PAD <<"2.Nhap tuoi: "; int b;
        cin >> b; nv_temp.settuoi(b);
        cout<< PAD <<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; nv_temp.setgioitinh((Kieugioitinh)c);
        cout<< PAD <<"4.Nhap SDT: ";string d;
        cin >> d; nv_temp.setphone(d); cin.ignore();
        cout<< PAD <<"5.Nhap mat khau: ";
        mk = nhapMK();
        string mk_xacnhan;
        cout << PAD <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        while(mk != mk_xacnhan){
            cout << PAD << RED <<"Mat khau khong trung khop! Vui long nhap lai: " << RESET; mk = nhapMK();
            cout << PAD <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        }
        nv_temp.changeMK(mk_xacnhan);
        cout<< PAD << GREEN <<"------ Ban dang ki tai khoan nhan vien thanh cong ------\n" << RESET;
        ghifileNHANVIEN(nv_temp);
        nv.push_back(nv_temp);
        return nv_temp.getuID();
    }
    if(k==3){
        QuanLy ql_temp;
        bool check = false;
        int n = 0;
        do{
            cout << PAD <<"Vui long nhap ma xac thuc (nhap '0' de thoat): "; string maxacthuc;
            maxacthuc = nhapMK();
            if(maxacthuc == "QL2026"){
                check = true;
            }
            else if(maxacthuc == "0"){
                cout << PAD << RED <<"Dang ky that bai." << RESET << endl;
                return 0;
            }
            else{
                cout << PAD << RED <<"Ma xac thuc khong chinh xac!!! Vui long nhap lai." << RESET << endl;
                n++;
                cout << PAD <<"Ban chi con " << 3 - n << " lan thu!!!" << endl;
                if(n >= 3){
                    int thoi_gian_khoa = 10;
                    cout << PAD << RED <<"Ban da nhap sai qua nhieu lan" << RESET << endl;
                    for(int i = thoi_gian_khoa; i >= 0; i--){
                        cout <<"\r" << PAD <<"Vui long thu lai sau: " << i << " giay..." << flush;
                        this_thread::sleep_for(seconds(1));
                    }
                    n = 0;
                }
            }
        }while(check == false);
        if(ql.size() == 0) {
            long long t = 100000;
            ql_temp.setuID(t);
        } else if(ql.size() != 0) {
            long long t= ql[ql.size()-1].getuID() + 1;
            ql_temp.setuID(t);
        }
        cout<< PAD <<"0.ID dang nhap cua ban la: " << GREEN << ql_temp.getuID() << RESET << endl;
        cin.ignore();
        cout<< PAD <<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); ql_temp.setten(a);
        cout<< PAD <<"2.Nhap tuoi: "; int b;
        cin >> b; ql_temp.settuoi(b);
        cout<< PAD <<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; ql_temp.setgioitinh((Kieugioitinh)c);
        cout<< PAD <<"4.Nhap SDT: ";string d;
        cin >> d; ql_temp.setphone(d); cin.ignore();
        cout<< PAD <<"5.Nhap mat khau: ";
        mk = nhapMK();
        string mk_xacnhan;
        cout << PAD <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        while(mk != mk_xacnhan){
            cout << PAD << RED <<"Mat khau khong trung khop! Vui long nhap lai: " << RESET; mk = nhapMK();
            cout << PAD <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        }
        ql_temp.changeMK(mk_xacnhan);
        cout<< PAD << GREEN <<"------ Ban dang ki tai khoan quan li thanh cong ------\n" << RESET;
        ghifileQUANLY(ql_temp);
        ql.push_back(ql_temp);
        return ql_temp.getuID();
    } while(true);
}

bool docfileKH(vector<KhachHang> &kh){
    ifstream in;
    in.open("khachhang.txt", ios::in);
    if(in.is_open()){
        string dong;
        while(getline(in,dong)){
            stringstream ss(dong);
            string ten, tuoi, uID, gioitinh, phone, password;
            if(dong.empty()) continue;
            if(getline(ss,uID,'|') && getline(ss,ten,'|') && getline(ss,tuoi,'|') && getline(ss,gioitinh,'|') && getline(ss,password,'|') && getline(ss,phone,'|')){
                KhachHang temp;
                temp.setuID(stoll(uID));
                temp.setten(ten);
                temp.settuoi(stoi(tuoi));
                temp.setgioitinh((Kieugioitinh)stoi(gioitinh));
                temp.changeMK(password);
                temp.setphone(phone);
                kh.push_back(temp);
            }
        }
        in.close();
        return true;
    } else {
        return false;
    }
}

bool docfileNV(vector<NhanVien> &nv){
    ifstream in;
    in.open("nhanvien.txt", ios::in);
    if(in.is_open()){
        string dong;
        while(getline(in,dong)){
            stringstream ss(dong);
            string ten, tuoi, uID, gioitinh, phone, password;
            if(dong.empty()) continue;
            if(getline(ss,uID,'|') && getline(ss,ten,'|') && getline(ss,tuoi,'|') && getline(ss,gioitinh,'|') && getline(ss,password,'|') && getline(ss,phone,'|')){
                NhanVien temp;
                temp.setuID(stoll(uID));
                temp.setten(ten);
                temp.settuoi(stoi(tuoi));
                temp.setgioitinh((Kieugioitinh)stoi(gioitinh));
                temp.changeMK(password);
                temp.setphone(phone);
                nv.push_back(temp);
            }
        }
    }
    else{
        return false;
    }
    in.close();
    return true;
}

bool docfileQL(vector<QuanLy> &ql){
    ifstream in;
    in.open("quanly.txt", ios::in);
    if(in.is_open()){
        string dong;
        while(getline(in,dong)){
            stringstream ss(dong);
            string ten, tuoi, uID, gioitinh, phone, password;
            if(dong.empty()) continue;
            if(getline(ss,uID,'|') && getline(ss,ten,'|') && getline(ss,tuoi,'|') && getline(ss,gioitinh,'|') && getline(ss,password,'|') && getline(ss,phone,'|')){
                QuanLy temp;
                temp.setuID(stoll(uID));
                temp.setten(ten);
                temp.settuoi(stoi(tuoi));
                temp.setgioitinh((Kieugioitinh)stoi(gioitinh));
                temp.changeMK(password);
                temp.setphone(phone);
                ql.push_back(temp);
            }
        }
    }
    else{
            return false;
    }
    in.close();
    return true;
}

bool capnhatFileKH(vector<KhachHang> &kh){
    ofstream out;
    out.open("khachhang.txt", ios::out); 
    if(out.is_open()){
        for(int i = 0; i < kh.size(); i++){
            out << kh[i].getuID() <<"|"<< kh[i].getTen() <<"|"<< kh[i].getTuoi() <<"|"<< kh[i].getGioitinh() <<"|"<< kh[i].getMK() <<"|"<< kh[i].getPhone() <<"|\n";
        }
        out.close();
        return true;
    }
    return false;
}

bool capnhatFileNV(vector<NhanVien> &nv){
    ofstream out;
    out.open("nhanvien.txt", ios::out);
    if(out.is_open()){
        for(int i = 0; i < nv.size(); i++){
            out << nv[i].getuID() <<"|"<< nv[i].getTen() <<"|"<< nv[i].getTuoi() <<"|"<< nv[i].getGioitinh() <<"|"<< nv[i].getMK() <<"|"<< nv[i].getPhone() <<"|\n";
        }
        out.close();
        return true;
    }
    return false;
}

bool capnhatFileQL(vector<QuanLy> &ql){
    ofstream out;
    out.open("quanly.txt", ios::out);
    if(out.is_open()){
        for(int i = 0; i < ql.size(); i++){
            out << ql[i].getuID() <<"|"<< ql[i].getTen() <<"|"<< ql[i].getTuoi() <<"|"<< ql[i].getGioitinh() <<"|"<< ql[i].getMK() <<"|"<< ql[i].getPhone() <<"|\n";
        }
        out.close();
        return true;
    }
    return false;
}

bool docfileMonAn(vector<MonAn> &thucdon){
    fstream doc; 
    int n;
    string temp, line;
    doc.open("ThucDon.txt", ios::in);
    if(doc.is_open()){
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
        return false;
    }
    doc.close();
    return true;
}

bool ghifileMonAn(vector<MonAn> &thucdon){
    int n = 1;
    string ten;
    long long gia;
    MonAn temp;
    fstream ghi;
    ghi.open("ThucDon.txt", ios::out);
    if(ghi.is_open()){
        for(auto it = thucdon.begin(); it != thucdon.end(); it++){
            ghi << it->getIDMon() << "|" << it->getTenMon() << "|" << it->getGiaTien() << endl;
        }
    }
    else{
        return false;
    }
    ghi.close();
    return true;
}

void firstdisplay(){
    // Khung WELCOME
    system("cls");
    cout << PAD << LINE << endl;
    cout << PAD << "|                              -WELCOME-                             |\n";
    cout << PAD << "|                                                                    |\n";
    cout << PAD << "|                     -HE THONG QUAN LY NHA HANG-                    |\n";
    cout << PAD << "|                                                                    |\n";
    cout << PAD << "|  Thanh vien:                                                       |\n";
    cout << PAD << "|  - Nguyen Minh Thanh                 25VDT/106250375               |\n";
    cout << PAD << "|  - Vo Quang Bach                     25VDT/106250325               |\n";
    cout << PAD << "|                                                                    |\n";
    cout << PAD << "|  Giang vien huong dan:                                             |\n";
    cout << PAD << "|  - Nguyen Duy Nhat Vien              Khoa Dien Tu - Vien Thong     |\n";
    cout << PAD << "|                                                                    |\n";
    cout << PAD << "|  Hoc phan:                                                         |\n";
    cout << PAD << "|  - PBL1: Lap Trinh                                                 |\n";
    cout << PAD << LINE << endl;
    
    // Khung MENU dính liền ở dưới
    cout << PAD << "+--------------------------------MENU--------------------------------+\n";
    cout << PAD << "|                       1. Dang nhap                                 |\n";
    cout << PAD << "|                       2. Dang ky                                   |\n";
    cout << PAD << "|                       3. Thoat phan mem                            |\n";
    cout << PAD << LINE << endl;
}

string formatMoney(long long money) {
    string s = to_string(money);
    int n = s.length();
    for (int i = n - 3; i > 0; i -= 3) {
        s.insert(i, ".");
    }
    return s;
}

void hienthiMenu(const vector<MonAn> &thucdon){
    system("cls");
    int total_width = 70; 
    cout << PAD << setfill('=') << setw(total_width) << "" << endl;
    cout << setfill(' '); 
    cout << PAD << "|                           MENU NHA HANG                            |\n";
    cout << PAD << setfill('=') << setw(total_width) << "" << endl;
    cout << "\n" << PAD << "* KHAI VI " << setfill('-') << setw(total_width - 11) << "" << "*\n";

    cout << setfill('.'); 
    for(auto it = thucdon.begin(); it != thucdon.end(); it++){
        if(it->getIDMon() >= 100 && it->getIDMon() <= 199){
            cout << PAD << left << setw(52) << "  [" + to_string(it->getIDMon()) + "] " + it->getTenMon() << right << setw(18) << formatMoney(it->getGiaTien()) + "d" << endl;
        }
    }
    cout << setfill(' ');
    cout << "\n" << PAD << "* MON CHINH " << setfill('-') << setw(total_width - 13) << "" << "*\n";
    cout << setfill('.');
    for(auto it = thucdon.begin(); it != thucdon.end(); it++){
        if(it->getIDMon() >= 200 && it->getIDMon() <= 299){
            cout << PAD << left << setw(52) << "  [" + to_string(it->getIDMon()) + "] " + it->getTenMon() << right << setw(18) << formatMoney(it->getGiaTien()) + "d" << endl;
        }
    }
    cout << setfill(' ');
    cout << "\n" << PAD << "* TRANG MIENG " << setfill('-') << setw(total_width - 15) << "" << "*\n";
    cout << setfill('.');
    for(auto it = thucdon.begin(); it != thucdon.end(); it++){
        if(it->getIDMon() >= 300 && it->getIDMon() <= 399){
            cout << PAD << left << setw(52) << "  [" + to_string(it->getIDMon()) + "] " + it->getTenMon() << right << setw(18) << formatMoney(it->getGiaTien()) + "d" << endl;
        }
    }

    cout << setfill(' ');
    cout << "\n" << PAD << "+" << setfill('-') << setw(total_width - 2) << "" << "+\n";
    cout << setfill(' '); 
}

void quanlithucdon(vector<MonAn> &thucdon){
    int n = 1;
    string ten;
    long long gia;
    MonAn temp;
    int choice;
    
    cout << PAD << LINE << endl;
    cout << PAD << "|                        QUAN LY THUC DON                            |\n";
    cout << PAD << "|                       1. Them mon an                               |\n";
    cout << PAD << "|                       2. Xoa mon an                                |\n";
    cout << PAD << "|                       0. Thoat / Quay lai                          |\n";
    cout << PAD << LINE << endl;
    cout << PAD << "NHAP LUA CHON CUA BAN: "; cin >> choice;
    
    while(choice != 0 && choice != 1 && choice != 2){
        cout << PAD << RED << "Lua chon khong hop le. Vui long nhap lai!" << RESET << endl;
        cout << PAD << "NHAP LUA CHON CUA BAN: "; cin >> choice;
    }
    if(choice == 0) n = 0;
    while(n != 0){
        switch(choice){
            case 1:{
                system("cls");
                cout << PAD << LINE << endl;
                cout << PAD << "|                      THEM MON AN VAO THUC DON                      |\n";
                cout << PAD << "|                          CHON LOAI MON AN                          |\n";
                cout << PAD << "|                       1. Khai vi                                   |\n";
                cout << PAD << "|                       2. Mon chinh                                 |\n";
                cout << PAD << "|                       3. Trang mieng                               |\n";
                cout << PAD << "|                       0. Huy / Quay lai                            |\n";
                cout << PAD << LINE << endl;
                cout << PAD << "NHAP LUA CHON CUA BAN: "; cin >> n;
                if (n == 0) break; 

                while (n < 1 || n > 3) {
                    cout << PAD << RED << "Lua Chon Khong Hop Le. Vui Long Nhap Lai!" << RESET << endl;
                    cout << PAD << "NHAP LUA CHON CUA BAN: ";
                    cin >> n;
                    if(n == 0) break; 
                }
                if(n == 0) break;
                int min_bound = n * 100;
                int max_bound = min_bound + 99;
                int n_max = min_bound - 1;  
                for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                    if(it->getIDMon() > max_bound) break; 
                    else if(it->getIDMon() >= min_bound){
                            n_max = it->getIDMon();
                    }
                }
                temp.setIDMon(n_max + 1);
                cout << PAD << "ID mon an moi se la: " << temp.getIDMon() << endl;
                cout << PAD << "Nhap ten mon an: "; cin.ignore(); getline(cin, ten); temp.setTenMon(ten);
                cout << PAD << "Nhap gia tien (VND): "; cin >> gia; temp.setGiaTien(gia);
                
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
                cout << PAD << GREEN << "------ Da Them Mon An Vao Thuc Don Thanh Cong! ------\n\n" << RESET;
                cout << PAD << "Tiep tuc Them mon an? (1. Co, 0. Khong): "; cin >> n;
                while(n != 0 && n != 1){
                    cout << PAD << RED << "Lua Chon Khong Hop Le. Vui Long Nhap Lai!" << RESET << endl;
                    cout << PAD << "Tiep tuc Them mon an? (1. Co, 0. Khong): "; cin >> n;
                }
                break;
            }
            case 2:{
                system("cls");
                int id_xoa;
                cout << PAD << LINE << endl;
                cout << PAD << "|                     XOA MON AN KHOI THUC DON                       |\n";
                cout << PAD << LINE << endl;
                hienthiMenu(thucdon);
                cout << PAD << "Nhap ID mon an can xoa: "; cin >> id_xoa;
                bool check_xoa = false;
                for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                    if(it->getIDMon() == id_xoa){
                        thucdon.erase(it);
                        check_xoa = true;
                        cout << PAD << GREEN << "------ Da xoa mon an khoi thuc don thanh cong! ------\n\n" << RESET;
                        break;
                    }
                }
                if(check_xoa == false){
                    cout << PAD << RED << "Khong tim thay mon an co ID vua nhap!" << RESET << endl;
                }
                ghifileMonAn(thucdon);
                cout << PAD << "Tiep tuc xoa mon an khoi thuc don? (1. Co, 0. Khong): "; cin >> n;
                while(n != 0 && n != 1){
                    cout << PAD << RED << "Lua chon khong hop le. Vui long nhap lai!" << RESET << endl;
                    cout << PAD << "Tiep tuc xoa mon an khoi thuc don? (1. Co, 0. Khong): "; cin >> n;
                }
                break;
            }
        }
    }
}
int timeToMinutes(string timeStr) {
    int pos = timeStr.find(':');
    while(pos == string::npos){
        cout << PAD << "Nhap sai dinh dang. Vui long nhap lai (hh:mm): ";
        cin >> timeStr;
        pos = timeStr.find(':');
    }
    int hours = stoi(timeStr.substr(0, pos));
    int minutes = stoi(timeStr.substr(pos + 1));
    return hours * 60 + minutes;
}
string minutesToTime(int totalMinutes) {
    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;
    string hStr = (hours < 10) ? "0" + to_string(hours) : to_string(hours);
    string mStr = (minutes < 10) ? "0" + to_string(minutes) : to_string(minutes);
    return hStr + ":" + mStr;
}

bool docfileBanAn(vector<BanAn> &banan){
    fstream doc;
    doc.open("BanAn.txt", ios::in);
    if(doc.is_open()){
        string temp;
        while(getline(doc,temp)){
            if(temp.empty()) continue;
            stringstream ss(temp);
            string SoBan, TrangThai, GioDat, TenKhachHang, SDT, SucChua;
            BanAn banan_temp;
            int n = 0;
            getline(ss, SoBan, '|');
            getline(ss, SucChua, '|');
            getline(ss, TrangThai, '|');
            while(getline(ss, GioDat, '-')){
                getline(ss,TenKhachHang,'-');
                getline(ss,SDT,'|');
                ThongTinDatBan khach_temp;
                khach_temp.GioDatBan = GioDat;
                khach_temp.TenKhachHang = TenKhachHang;
                khach_temp.SDT = SDT;
                banan_temp.themKhachDatTruoc(khach_temp);
            }
            banan_temp.setSoBan(stoi(SoBan));
            banan_temp.setTrangThai((State)stoi(TrangThai));
            banan_temp.setSucChua(stoi(SucChua));
            banan.push_back(banan_temp);
        }
        doc.close();
        return true;
    }
    else{
        return false;
    }
}
bool ghifileBanAn(vector<BanAn> &banan){
    fstream ghi;
    ghi.open("BanAn.txt", ios::out);
    if(ghi.is_open()){
        for(auto it = banan.begin(); it != banan.end(); it++){
            ghi <<it->getSoBan() << '|' << it->getSucChua() <<'|' << (int)it->getTrangThai() << '|';
            for(int i = 0; i < it->getdsGioDat().size(); i++){
                ghi << it->getdsGioDat()[i].GioDatBan <<"-" << it->getdsGioDat()[i].TenKhachHang << "-" << it->getdsGioDat()[i].SDT;
                if(i != it->getdsGioDat().size() - 1){
                    ghi << '|';
                }
            }
            ghi << endl;
        }
        ghi.close();
        return true;
    }
    else{
        return false;
    }
}
string getRealTime(){
    time_t t = time(0);
    tm* now = localtime(&t);
    int gio = now->tm_hour;   
    int phut = now->tm_min;   
    int totalMinutes = gio * 60 + phut;
    return minutesToTime(totalMinutes);
}
bool kiemTraGioHopLe(string t) {
    if (t.length() != 5) return false;
    if (t[2] != ':') return false;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue; 
        if (!isdigit(t[i])) return false; 
    }
    int h = stoi(t.substr(0, 2));
    int m = stoi(t.substr(3, 2));
    if (h < 0 || h > 23 || m < 0 || m > 59) return false;
    return true; 
}

void quanlyBanAn(vector<BanAn> &banan){
    int choice = -1; 

    while(choice != 0){
        system("cls"); 
        cout << PAD << LINE << endl;
        cout << PAD << "|                           QUAN LY BAN AN                           |\n";
        cout << PAD << "|                       1. Xep ban tai cho.                          |\n";
        cout << PAD << "|                       2. Nhan lich dat truoc.                      |\n";
        cout << PAD << "|                       3. Cap nhat trang thai ban.                  |\n";
        cout << PAD << "|                       4. Huy lich dat ban.                         |\n";
        cout << PAD << "|                       0. Thoat / Quay lai.                         |\n";
        cout << PAD << LINE << endl;
        cout << PAD << "NHAP LUA CHON CUA BAN: "; cin >> choice;

        switch(choice){
            case 1:{
                system("cls");
                int ThoiGianVao = timeToMinutes(getRealTime());
                int ThoiGianRa = ThoiGianVao + 150;
                cout << PAD << "Hien tai la: " << getRealTime() << endl;
                cout << PAD << LINE << endl;
                cout << PAD << "|                          XEP BAN TAI CHO                           |\n";
                cout << PAD << "|                    Danh Sach Ban An Con Trong                      |\n";
                cout << PAD << LINE << endl;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    if(it->getTrangThai() == 1){
                        bool hopLe = true;
                        vector<ThongTinDatBan> DSdattruoc = it->getdsGioDat();
                        for(int i = 0; i < DSdattruoc.size(); i++){
                            int ThoiGianDatTruoc = timeToMinutes(DSdattruoc[i].GioDatBan);
                            int ThoiGianDatXong = ThoiGianDatTruoc + 150;
                            if(ThoiGianVao < ThoiGianDatXong && ThoiGianRa > ThoiGianDatTruoc){
                                hopLe = false; 
                                break; 
                            }
                        }
                        if(hopLe){
                            cout << PAD << GREEN << " - Ban " << it->getSoBan() << " (Suc chua: " << it->getSucChua() << " Nguoi)" << RESET << endl;
                        }
                    }
                }
                int SoBan;
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout << "\n" << PAD << "Khach hang ngoi ban nao? (Nhap so ban, Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                    if(SoBan == 0) break; 
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                            cout << PAD << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break;
                string GioVao, TenKhachHang, SDT;
                ThongTinDatBan khach_moi;
                cout << PAD << "Nhap ten cua Khach Hang: "; cin.ignore(); getline(cin,TenKhachHang); 
                cout << PAD << "Nhap SDT cua Khach Hang: "; getline(cin,SDT);
                khach_moi.TenKhachHang = TenKhachHang;
                khach_moi.SDT = SDT;
                khach_moi.GioDatBan = getRealTime();
                
                it_ban->themKhachDatTruoc(khach_moi);
                it_ban->setTrangThai(DangCoKhach);
                ghifileBanAn(banan);
                cout << PAD << GREEN << "====== DA XEP BAN THANH CONG! ======" << RESET << endl;
                cout << PAD; system("pause"); 
                break;
            }
            case 2:{
                system("cls");
                cout << PAD << LINE << endl;
                cout << PAD << "|                    NHAN LICH DAT BAN TRONG NGAY                    |\n";
                cout << PAD << LINE << endl;
                cout << PAD << left << setw(22) << "SO BAN (SUC CHUA)" << "| KHUNG GIO CON TRONG (17:00 -> 23:00)" << endl;
                cout << PAD << setfill('-') << setw(70) << "-" << setfill(' ') << endl;
                
                int GioMoCua = timeToMinutes("17:00");   
                int GioDongCua = timeToMinutes("23:00"); 
                for(auto it = banan.begin(); it != banan.end(); it++){
                    string tenBan = "Ban " + to_string(it->getSoBan()) + " (" + to_string(it->getSucChua()) + " Nguoi)";
                    cout << PAD << left << setw(22) << tenBan << "| ";
                    vector<ThongTinDatBan> DSdattruoc = it->getdsGioDat();

                    sort(DSdattruoc.begin(), DSdattruoc.end(), [](const ThongTinDatBan& a, const ThongTinDatBan& b) {
                        return a.GioDatBan < b.GioDatBan; 
                    });

                    int thoiGianHienTai = GioMoCua;
                    if(it->getTrangThai() == BAOTRI){
                        cout << RED << "[BAN DANG BAO TRI - KHONG THE DAT]" << RESET << endl;
                        continue;
                    }
                    if(DSdattruoc.empty()){
                        cout << GREEN << "[" << minutesToTime(GioMoCua) << " -> " << minutesToTime(GioDongCua) << "]" << RESET << endl;
                    }
                    else {
                        for(int i = 0; i < DSdattruoc.size(); i++){
                            int GioKhachDen = timeToMinutes(DSdattruoc[i].GioDatBan);
                            int GioKhachVe = GioKhachDen + 150; 
                            if(thoiGianHienTai < GioKhachDen){
                                cout << GREEN << "[" << minutesToTime(thoiGianHienTai) << " -> " << minutesToTime(GioKhachDen) << "] " << RESET;
                            }
                            if (thoiGianHienTai < GioKhachVe) {
                                thoiGianHienTai = GioKhachVe;
                            }
                        }
                        if(thoiGianHienTai < GioDongCua){
                            cout << GREEN << "[" << minutesToTime(thoiGianHienTai) << " -> " << minutesToTime(GioDongCua) << "]" << RESET;
                        }
                        cout << endl;
                    }
                }
                cout << PAD << setfill('-') << setw(70) << "-" << setfill(' ') << endl;

                int banChon;
                string GioDat_Moi, TenKhach_Moi, SDT_Moi;
                
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout << "\n" << PAD << "Nhap So Ban khach muon dat (Nhap '0' de Huy/Quay lai): "; cin >> banChon;
                    if(banChon == 0) break;
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == banChon){
                            if(it->getTrangThai() != BAOTRI){
                                it_ban = it;
                            }
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << PAD << RED << "So ban khong ton tai hoac dang bao tri! Vui long nhap lai!" << RESET << endl;
                    }
                    else break;
                }
                if(banChon == 0) break;

                cout << PAD << "Nhap Gio khach den (hh:mm): "; cin >> GioDat_Moi;
                while(!kiemTraGioHopLe(GioDat_Moi)){
                    cout << PAD << RED << "Gio sai dinh dang! Vui long nhap lai (hh:mm): " << RESET;
                    cin >> GioDat_Moi;
                }
                int GioMoi_Vao = timeToMinutes(GioDat_Moi);
                int GioMoi_Ra = GioMoi_Vao + 150;
                if(GioMoi_Vao < GioMoCua || GioMoi_Ra > GioDongCua) {
                    cout << PAD << RED << "Ngoai thoi gian hoat dong (17h-23h) hoac qua gio dong cua!" << RESET << endl;
                    cout << PAD; system("pause");
                    break;
                }

                bool hopLe = true;
                vector<ThongTinDatBan> DSKiemTra = it_ban->getdsGioDat();
                for(int i = 0; i < DSKiemTra.size(); i++){
                    int GioCu_Vao = timeToMinutes(DSKiemTra[i].GioDatBan);
                    int GioCu_Ra = GioCu_Vao + 150;

                    if(GioMoi_Vao < GioCu_Ra && GioMoi_Ra > GioCu_Vao){
                        hopLe = false;
                        break;
                    }
                }

                if(hopLe == false){
                    cout << PAD << RED << "Bi trung gio voi khach khac! Vui long chon ban khac." << RESET << endl;
                }
                else {
                    cout << PAD << "Nhap Ten khach hang: "; cin.ignore(); getline(cin, TenKhach_Moi);
                    cout << PAD << "Nhap So dien thoai: "; cin >> SDT_Moi;

                    ThongTinDatBan khach_moi;
                    khach_moi.GioDatBan = GioDat_Moi;
                    khach_moi.TenKhachHang = TenKhach_Moi;
                    khach_moi.SDT = SDT_Moi;

                    it_ban->themKhachDatTruoc(khach_moi);
                    ghifileBanAn(banan);
                    cout << PAD << GREEN << "------ DA DAT BAN THANH CONG! ------" << RESET << endl;
                }
                cout << PAD; system("pause");
                break;
            }
            case 3:{
                system("cls");
                int SoBan;
                cout << PAD << LINE << endl;
                cout << PAD << "|                     CAP NHAT TRANG THAI BAN AN                     |\n";
                cout << PAD << LINE << endl;
                cout << PAD << "Nhap so ban muon chinh sua (Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                if(SoBan == 0) break;
                bool check = false;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    if(it->getSoBan() == SoBan){
                        int trangthai;
                        cout << PAD << "Trang thai moi Ban " << SoBan << " (1.Trong, 2.Co Khach, 3.Bao tri, 0.Huy): "; cin >> trangthai;
                        if(trangthai == 0){
                            cout << PAD << RED << "----- DA HUY THAO TAC! -----\n" << RESET;
                            check = true;
                            break;
                        }
                        it->setTrangThai((State)trangthai);
                        cout << PAD << GREEN << "--- DA CAP NHAT TRANG THAI BAN " << SoBan << " THANH CONG! ---\n" << RESET;
                        check = true;
                        break;
                    }
                }
                while(!check){
                    cout << PAD << RED << "So ban khong ton tai!" << RESET << endl;
                    cout << PAD << "Nhap lai so ban (Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                    if(SoBan == 0) break;

                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            int trangthai;
                            cout << PAD << "Trang thai moi Ban " << SoBan << " (1.Trong, 2.Co Khach, 0.Huy): "; cin >> trangthai;
                            if(trangthai == 0){
                                cout << PAD << RED << "----- DA HUY THAO TAC! -----\n" << RESET;
                                break;
                            }
                            it->setTrangThai((State)trangthai);
                            cout << PAD << GREEN << "--- DA CAP NHAT TRANG THAI BAN " << SoBan << " THANH CONG! ---\n" << RESET;
                            check = true;
                        }
                    }
                }
                ghifileBanAn(banan); 
                cout << PAD; system("pause");
                break;
            }
            case 4:{
                system("cls");
                cout << PAD << LINE << endl;
                cout << PAD << "|                    HUY LICH DAT BAN TRONG NGAY                     |\n";
                cout << PAD << LINE << endl;
                cout << PAD << left << setw(22) << "SO BAN (SUC CHUA)" << "| KHUNG GIO DA DAT (17:00 -> 23:00)" << endl;
                cout << PAD << setfill('-') << setw(70) << "-" << setfill(' ') << endl;
                
                int GioMoCua = timeToMinutes("17:00");
                int GioDongCua = timeToMinutes("23:00"); 

                for(auto it = banan.begin(); it != banan.end(); it++){
                    string tenBan = "Ban " + to_string(it->getSoBan()) + " (" + to_string(it->getSucChua()) + " Nguoi)";
                    cout << PAD << left << setw(22) << tenBan << "| ";
                    vector<ThongTinDatBan>& DSdattruoc = it->getdsGioDat();

                    sort(DSdattruoc.begin(), DSdattruoc.end(), [](const ThongTinDatBan& a, const ThongTinDatBan& b) {
                        return a.GioDatBan < b.GioDatBan; 
                    });

                    if(DSdattruoc.empty()){
                        cout << RED << "Chua co lich dat truoc!" << RESET << endl;
                    }
                    else {
                        for(int i = 0; i < DSdattruoc.size(); i++){
                            int GioKhachDen = timeToMinutes(DSdattruoc[i].GioDatBan);
                            int GioKhachVe = GioKhachDen + 150; 
                            cout << GREEN << "[" << DSdattruoc[i].GioDatBan << " -> " << minutesToTime(GioKhachVe) << "] " << RESET;
                        }
                        cout << endl;
                    }
                }
                cout << PAD << setfill('-') << setw(70) << "-" << setfill(' ') << endl;
                int SoBan;
                auto it_ban = banan.end();
                
                while(it_ban == banan.end()){
                    cout << "\n" << PAD << "Nhap So Ban muon xoa lich (Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                    if(SoBan == 0) break; 
                    
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << PAD << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break; 

                string GioVao;
                bool xoaThanhCong = false;
                vector<ThongTinDatBan>& listDatBan = it_ban->getdsGioDat(); 
                
                while(!xoaThanhCong){
                    cout << PAD << "Nhap gio muon xoa o Ban " << SoBan << " (hh:mm. Nhap '0' de huy): ";
                    cin >> GioVao;
                    if(GioVao == "0") break;

                    if(!kiemTraGioHopLe(GioVao)){
                        cout << PAD << RED << "Gio sai dinh dang!" << RESET << endl;
                        continue; 
                    }

                    for(auto it_dat = listDatBan.begin(); it_dat != listDatBan.end(); it_dat++){
                        if(timeToMinutes(it_dat->GioDatBan) == timeToMinutes(GioVao)){
                            listDatBan.erase(it_dat);
                            xoaThanhCong = true;
                            break; 
                        }
                    }

                    if(xoaThanhCong){
                        ghifileBanAn(banan); 
                        cout << PAD << GREEN << "--- DA XOA LICH DAT BAN LUC " << GioVao << " THANH CONG! ---" << RESET << endl;
                    } else {
                        cout << PAD << RED << "Khong tim thay lich dat nao vao luc " << GioVao << " o Ban so " << SoBan << RESET << endl;
                    }
                }
                cout << PAD; system("pause");
                break; 
            }
        }
    }
}

void chinhsuaBanAn(vector<BanAn> &banan){
    bool check = false;
    int n = 0;
    do{
        cout << PAD <<"Vui long nhap ma xac thuc (nhap '0' de thoat): "; string maxacthuc;
        maxacthuc = nhapMK();
        if(maxacthuc == "QL2026"){
            check = true;
        }
        else if(maxacthuc == "0"){
            cout << PAD << RED <<"Dang ky that bai." << RESET << endl;
            return;
        }
        else{
            cout << PAD << RED <<"Ma xac thuc khong chinh xac!!! Vui long nhap lai." << RESET << endl;
            n++;
            cout << PAD <<"Ban chi con " << 3 - n << " lan thu!!!" << endl;
            if(n >= 3){
                int thoi_gian_khoa = 10;
                cout << PAD << RED <<"Ban da nhap sai qua nhieu lan" << RESET << endl;
                for(int i = thoi_gian_khoa; i >= 0; i--){
                    cout <<"\r" << PAD <<"Vui long thu lai sau: " << i << " giay..." << flush;
                    this_thread::sleep_for(seconds(1));
                }
                n = 0;
                cout << endl;
            }
        }
    }while(check == false);

    int chon = -1; 
    while(chon != 0){
        system("cls");
        cout << PAD << LINE << endl;
        cout << PAD << "|                           CHINH SUA BAN AN                         |\n";
        cout << PAD << "|                       1. Them ban an                               |\n";
        cout << PAD << "|                       2. Xoa ban an                                |\n";
        cout << PAD << "|                       3. Chinh sua suc chua                        |\n";
        cout << PAD << "|                       4. Dat lai lich dat ban                      |\n";
        cout << PAD << "|                       0. Thoat / Quay lai                          |\n";
        cout << PAD << LINE << endl;
        cout << PAD << "NHAP LUA CHON CUA BAN: "; cin >> chon;
        
        switch(chon){
            case 1:{
                system("cls");
                cout << PAD << LINE << endl;
                cout << PAD << "|                            THEM BAN AN                             |\n";
                cout << PAD << LINE << endl;
                int stt = 0;
                int SucChua;
                BanAn banan_moi;
                stt = banan.size() + 1;
                cout << PAD << "So thu tu ban moi se la: " << stt << endl;
                cout << PAD << "Nhap suc chua cua ban so " << stt << ": "; cin >> SucChua;
                
                banan_moi.setSoBan(stt);
                banan_moi.setSucChua(SucChua);
                banan_moi.setTrangThai(Trong);
                banan.push_back(banan_moi);
                ghifileBanAn(banan);
                
                cout << PAD << GREEN <<"-------------- DA THEM BAN AN THANH CONG -------------" << RESET << endl;
                cout << PAD; system("pause");
                break;      
            }
            case 2:{
                system("cls");
                cout << PAD << LINE << endl;
                cout << PAD << "                            XOA BAN AN                              \n";
                cout << PAD << LINE << endl;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    cout << PAD << "Ban " << it->getSoBan() << " | Suc chua: " << it->getSucChua() << endl;
                }
                int SoBan;
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout << "\n" << PAD << "Nhap so ban muon xoa (Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                    if(SoBan == 0) break; 
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << PAD << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break;
                
                banan.erase(it_ban);
                for(int i = 0; i < banan.size(); i++){
                    banan[i].setSoBan(i + 1); 
                }
                ghifileBanAn(banan);
                
                cout << PAD << GREEN << "------ DA XOA BAN VA CAP NHAT LAI SO BAN THANH CONG! ------" << RESET << endl;
                cout << PAD; system("pause");
                break;
            }
            case 3:{
                system("cls");
                cout << PAD << LINE << endl;
                cout << PAD << "                        CHINH SUA SUC CHUA                          \n";
                cout << PAD << LINE << endl;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    cout << PAD << "Ban " << it->getSoBan() << " | Suc chua: " << it->getSucChua() << endl;
                }
                int SoBan;
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout << "\n" << PAD << "Nhap so ban muon chinh sua (Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                    if(SoBan == 0) break; 
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << PAD << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break;
                
                int SucChua;
                cout << PAD << "Nhap suc chua moi cho Ban " << SoBan << ": "; cin >> SucChua;
                it_ban->setSucChua(SucChua);
                ghifileBanAn(banan);
                
                cout << PAD << GREEN << "------ DA CHINH SUA SUC CHUA THANH CONG! ------" << RESET << endl;
                cout << PAD; system("pause");
                break; 
            }
            case 4:{
                system("cls");
                cout << PAD << DASH << endl;
                cout << PAD << "                       DAT LAI LICH DAT BAN                         \n";
                cout << PAD << DASH << endl;
                bool xacThucXoa = false;
                int saiPass = 0;
                
                do{
                    cout << PAD << "Xac thuc chuc nang 'Dat lai lich dat ban' ('0' de thoat): "; 
                    string maxacthuc;
                    maxacthuc = nhapMK();
                    if(maxacthuc == "NV2026"){
                        xacThucXoa = true;
                    }
                    else if(maxacthuc == "0"){
                        cout << PAD << RED << "Huy thao tac!" << RESET << endl;
                        break; 
                    }
                    else{
                        cout << PAD << RED << "Ma xac thuc khong chinh xac!!! Vui long nhap lai." << RESET << endl;
                        saiPass++;
                        cout << PAD <<"Ban chi con " << 3 - saiPass << " lan thu!!!" << endl;
                        if(saiPass >= 3){
                            int thoi_gian_khoa = 10;
                            cout << PAD << RED << "Ban da nhap sai qua nhieu lan. " << RESET;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\r" << PAD <<"Vui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            saiPass = 0;
                            cout << endl;
                        }
                    }
                }while(!xacThucXoa);

                if(!xacThucXoa) {
                    cout << PAD; system("pause");
                    break; 
                }

                int xacNhan; 
                cout << "\n" << PAD << RED <<"Ban co chac chan XOA TAT CA LICH KHONG? (1. CO, 0. KHONG): " << RESET;
                cin >> xacNhan; 
                
                if(xacNhan == 1){
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        it->getdsGioDat().clear();
                        it->setTrangThai(Trong); 
                    }
                    ghifileBanAn(banan);
                    cout << PAD << GREEN << "------ DA XOA TAT CA LICH DAT BAN ------" << RESET << endl;
                } else {
                    cout << PAD << "------ DA HUY THAO TAC XOA ------" << endl;
                }
                
                cout << PAD; system("pause");
                break;
            }
            case 0:
                break;
            default:
                cout << PAD << RED << "Lua chon khong hop le. Vui long chon lai!" << RESET << endl;
                cout << PAD; system("pause");
                break;
        }
    }
}

void goiMon(vector<BanAn> &DSban, const vector<MonAn> &thucdon){
    int soban;
    system("cls"); // Xóa màn hình lúc mới vô gọi món
    cout << PAD << LINE << endl;
    cout << PAD << "|                         CHUC NANG GOI MON                          |\n";
    cout << PAD << LINE << endl;
    auto it_ban = DSban.end();
    while(it_ban == DSban.end()){
        cout << PAD << "Nhap so ban muon goi mon (Nhan Nhap '0' de Huy/Quay lai): "; cin >> soban;
        if (soban == 0) return;
        for(auto it = DSban.begin(); it != DSban.end(); it++){
            if(it->getSoBan() == soban){
                it_ban = it;
                break;
            }
        }
        if(it_ban == DSban.end()) cout << PAD << RED << "So ban khong ton tai!" << RESET << endl;
    }

    it_ban->setTrangThai(DangCoKhach);
    ghifileBanAn(DSban);
    
    hienthiMenu(thucdon); // Lệnh ni sẽ tự clear màn hình và in thực đơn
    
    string luachon;
    int soLuong; 
    
    cout << "\n" << PAD << "*** BAT DAU GOI MON CHO BAN SO " << soban << " ***\n";
    
    while(true){
        cout << PAD << "Nhap ID mon an (Nhap '0' de dung/huy): ";
        cin >> luachon;
        
        if(luachon == "0"){
            break; 
        }
        
        try {
            int idMon = stoi(luachon); 
            bool timThay = false;
            
            for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                if(it->getIDMon() == idMon){
                    timThay = true;
                    cout << PAD << " -> Nhap so luong cho [" << it->getTenMon() << "]: ";
                    cin >> soLuong;
                    
                    if (soLuong > 0) {
                        for (int k = 0; k < soLuong; k++) {
                            DSban[soban-1].goiMonChoBan(*it);
                        }
                        cout << PAD << GREEN << " ===> Da them " << soLuong << " phan [" << it->getTenMon() << "] vao ban " << soban << "!\n\n" << RESET;
                    } else {
                        cout << PAD << RED << " ===> Loi: So luong phai lon hon 0!\n\n" << RESET;
                    }
                    break;
                }
            }
            if(!timThay){
                cout << PAD << RED << " ===> Khong tim thay mon co ID: " << idMon << "!\n\n" << RESET;
            }
        } 
        catch (const invalid_argument& e) {
            // Cập nhật lại câu báo lỗi
            cout << PAD << RED << " ===> Loi: Chi nhap ID(so) hoac '0' de dung!\n\n" << RESET; 
        }
    }
    cout << "\n" << PAD << "=> Goi mon hoan tat cho ban so " << soban << "!\n";
    cout << PAD << "=> Tong tien tam tinh: " << GREEN << formatMoney(DSban[soban-1].getDonHang().getTongGiaTien()) << " VND\n" << RESET;
}

void xuatHoaDonRaFile(vector<BanAn> &DSban) {
    int soban;
    system("cls"); // Thêm cái ni để xóa màn hình cho gọn gàng
    cout << PAD << LINE << endl;
    cout << PAD << "|                      THANH TOAN VA XUAT BILL                       |\n";
    cout << PAD << LINE << endl;
    
    if(DSban.empty()) {
        cout << PAD << "=> He thong chua co du lieu ban an!\n";
        return;
    }

    auto it_ban = DSban.end();
    while(it_ban == DSban.end()){
        cout << PAD << "Khach hang ngoi ban nao? (Nhap '0' de Huy/Quay lai): "; cin >> soban;
        if(soban == 0) return; 
        for(auto it = DSban.begin(); it != DSban.end(); it++){
            if(it->getSoBan() == soban){
                it_ban = it;
                break;
            }
        }
        if(it_ban == DSban.end()){
            cout << PAD << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
        }
    }

    BanAn &banChon = DSban[soban - 1];

    if (banChon.getTrangThai() == Trong || banChon.getTrangThai() == BAOTRI) {
        cout << PAD << "=> Ban " << soban << " dang TRONG hoac BAO TRI!\n";
        return;
    }

    DonHang dh = banChon.getDonHang();
    vector<MonAn> dsMon = dh.getDanhsachMonAn();

    if (dsMon.empty()) {
        cout << PAD << "=> Ban " << soban << " dang co khach nhung chua goi mon!\n";
        banChon.donBan(); 
        return;
    }
    string thoigian=getRealTime();
    int pos = thoigian.find(":");
    thoigian[pos]='-';
    string tenFile = "HoaDon_Ban_" + to_string(soban) + " - " + thoigian + ".txt";
    ofstream fileOut;
    fileOut.open(tenFile, ios::out);

    if (!fileOut.is_open()) {
        cout << PAD << RED << "=> Loi: Khong the tao duoc file hoa don!\n" << RESET;
        return;
    }

    int width = 52; 
    
    fileOut << "\n";
    fileOut << PAD << setfill('=') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << PAD << "|               NHA HANG DANG CAP                  |\n";
    fileOut << PAD << "|               HOA DON THANH TOAN                 |\n";
    fileOut << PAD << setfill('=') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    
    fileOut << PAD << "  Ban so: " << soban << "\n";
    fileOut << PAD << setfill('-') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    
    fileOut << PAD << left << setw(30) << "  Ten Mon" 
         << right << setw(5) << "SL" 
            << right << setw(17) << "Thanh Tien" << "\n";
    fileOut << PAD << setfill('-') << setw(width) << "" << endl;
    fileOut << setfill(' ');

    vector<string> tenMonDaIn;
    for (int i = 0; i < dsMon.size(); i++) {
        bool daIn = false;
        for (string ten : tenMonDaIn) {
            if (ten == dsMon[i].getTenMon()) {
                daIn = true;
                break;
            }
        }

        if (!daIn) {
            int soLuongGop = 0;
            long long thanhTien = 0;
            for (int j = 0; j < dsMon.size(); j++) {
                if (dsMon[j].getTenMon() == dsMon[i].getTenMon()) {
                    soLuongGop++;
                    thanhTien += dsMon[j].getGiaTien();
                }
            }
            tenMonDaIn.push_back(dsMon[i].getTenMon()); 
            
            string tenMon = dsMon[i].getTenMon();
            int maxLen = 25; 

            if (tenMon.length() <= maxLen) {
                fileOut << PAD << "  " << left << setw(28) << tenMon 
                        << right << setw(5) << soLuongGop 
                        << right << setw(17) << formatMoney(thanhTien) + "d" << "\n";
            } else {
                int spacePos = tenMon.find_last_of(" ", maxLen);
                if (spacePos == string::npos || spacePos == 0) spacePos = maxLen; 

                string dong1 = tenMon.substr(0, spacePos);
                string phanConLai = tenMon.substr(spacePos + 1); 

                fileOut << PAD << "  " << left << setw(28) << dong1 
                        << right << setw(5) << soLuongGop 
                        << right << setw(17) << formatMoney(thanhTien) + "d" << "\n";

                while (phanConLai.length() > 0) {
                    int nextCut = phanConLai.length();
                    if (phanConLai.length() > maxLen) {
                        nextCut = phanConLai.find_last_of(" ", maxLen);
                        if (nextCut == string::npos || nextCut == 0) nextCut = maxLen;
                    }
                    
                    string dongTiep = phanConLai.substr(0, nextCut);
                    if (nextCut < phanConLai.length()) {
                        phanConLai = phanConLai.substr(nextCut + 1);
                    } else {
                        phanConLai = ""; 
                    }
                    fileOut << PAD << "    " << left << setw(26) << dongTiep << "\n";
                }
            }
        }
    }

    fileOut << PAD << setfill('-') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << PAD << left << setw(35) << "  TONG CONG: " 
            << right << setw(17) << formatMoney(dh.getTongGiaTien()) + "d" << "\n";
    fileOut << PAD << setfill('=') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << PAD << "           THONG TIN CHUYEN KHOAN (MB BANK)         \n";
    fileOut << PAD << "      1. 0918815563 - NGUYEN MINH THANH             \n";
    fileOut << PAD << "      2. 0915074881 - VO QUANG BACH                 \n";
    fileOut << PAD << setfill('-') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << PAD << "          CAM ON QUY KHACH VA HEN GAP LAI!          \n";
    fileOut << PAD << setfill('=') << setw(width) << "" << endl;
    
    fileOut.close();
    banChon.donBan();
    ghifileBanAn(DSban);
    cout << "\n" << PAD << GREEN << "=> Da in hoa don ra file [" << tenFile << "]!\n" << RESET;
    cout << PAD << "=> Ban " << soban << " da duoc don dep ve trang thai TRONG.\n";
}

void displayChucNangKH(KhachHang kh){
    system("cls");
    cout << PAD << "[" << kh.getTen() << " - ID: " << kh.getuID() << "]\n";
    cout << PAD << "+---------------------- CHUC NANG KHACH HANG ------------------------+\n";
    cout << PAD << "|                       1. Hien thi MENU                             |\n";
    cout << PAD << "|                       2. Doi mat khau                              |\n";
    cout << PAD << "|                       3. Dang xuat                                 |\n";
    cout << PAD << LINE << endl;
}

void displayChucNangNV(NhanVien nv){
    system("cls");
    cout << PAD << "[" << nv.getTen() << " - ID: " << nv.getuID() << "]\n";
    cout << PAD << "+----------------------- CHUC NANG NHAN VIEN ------------------------+\n";
    cout << PAD << "|                       1. Hien thi MENU                             |\n";
    cout << PAD << "|                       2. Quan ly ban an                            |\n";
    cout << PAD << "|                       3. Goi mon                                   |\n";
    cout << PAD << "|                       4. Thanh toan & xuat hoa don                 |\n";
    cout << PAD << "|                       5. Doi mat khau                              |\n";
    cout << PAD << "|                       6. Dang xuat                                 |\n";
    cout << PAD << LINE << endl;
}

void displayChucNangQL(QuanLy ql){
    system("cls");
    cout << PAD << "[" << ql.getTen() << " - ID: " << ql.getuID() << "]\n";
    cout << PAD << "+------------------------ CHUC NANG QUAN LY -------------------------+\n";
    cout << PAD << "|                       1. Hien thi MENU                             |\n";
    cout << PAD << "|                       2. Quan ly ban an                            |\n";
    cout << PAD << "|                       3. Goi mon                                   |\n";
    cout << PAD << "|                       4. Thanh toan & xuat hoa don                 |\n";
    cout << PAD << "|                       5. Quan ly thuc don                          |\n";
    cout << PAD << "|                       6. Doi mat khau                              |\n";
    cout << PAD << "|                       7. Chinh sua ban an                          |\n";
    cout << PAD << "|                       8. Dang xuat                                 |\n";
    cout << PAD << LINE << endl;
}

int main(){
    vector<KhachHang> kh;
    if(docfileKH(kh)){
        cout<<"Doc file khach hang thanh cong!\n";
    } else cout<<"KHONG DOC DUOC FILE KHACH HANG";
    vector<NhanVien> nv;
    if(docfileNV(nv)){
        cout<<"Doc file nhan vien thanh cong!\n";
    } else cout<<"KHONG DOC DUOC FILE NHAN VIEN";
    vector<QuanLy> ql;
    if(docfileQL(ql)){
        cout<<"Doc file quan ly thanh cong!\n";
    } else cout<<"KHONG DOC DUOC FILE QUAN LY";
    vector<MonAn> thucdon;
    if(docfileMonAn(thucdon)){
        cout<<"Doc file thuc don thanh cong!\n";
    } else cout<<"KHONG DOC DUOC FILE THUC DON";
    vector<BanAn> DSban;
    if(docfileBanAn(DSban)){
        cout<<"Doc file ban an thanh cong!\n";
    } else cout<<"KHONG DOC DUOC FILE BAN AN";
    system("pause");
    long long login_id;
    do{
        firstdisplay();
        int k;
        cout << PAD << "NHAP LUA CHON CUA BAN (1-3): ";
        cin>>k;
        while(!(k>=1 && k<=3)){
            cout << PAD << RED << "-- LUA CHON KHONG HOP LE! --\n" << RESET;
            cout << PAD << "NHAP LUA CHON CUA BAN (1-3): ";
            cin>>k;
        }
        if(k==1){
            login_id=dangnhap(kh,nv,ql);
        }
        if(k==2){
            login_id=dangky(kh, nv, ql);
        }
        if(k==3){
            cout<<"\n" << RED << PAD << "---------------------- KET THUC ----------------------\n" << RESET;
            cout << PAD; system("pause");
            return 0;
        }
        this_thread::sleep_for(seconds(2));
        if(login_id>=300000){ 
            int n;
            int index_kh=-1;
            KhachHang kh_current;
            for(int i=0;i<kh.size();i++){
                if(login_id==kh[i].getuID()){
                    kh_current=kh[i];
                    index_kh = i;
                    break;
                }
            }
            do{
                displayChucNangKH(kh_current);
                cout << PAD << "NHAP LUA CHON CUA BAN (1-3): ";
                cin>>n;
                while(!(n>=1 && n<=3)){
                    cout << PAD << RED << "-- LUA CHON KHONG HOP LE! --\n" << RESET;
                    cout << PAD << "NHAP LUA CHON CUA BAN (1-3): ";
                    cin>>n;
                }
                switch(n){
                    case 1:
                        cout<<endl;
                        hienthiMenu(thucdon);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 2:
                        cout<<endl;
                        kh[index_kh].doimatkhau();
                        capnhatFileKH(kh);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 3:
                        cout<<"\n" << PAD << "--------------- DANG XUAT THANH CONG ---------------\n";
                        cout << PAD; system("pause");
                        system("cls");
                        break;
                }
            } while(n!=3);
        }

        if(login_id<300000 && login_id>=200000){ 
            int n;
            int index_nv=-1;
            NhanVien nv_current;
            for(int i=0;i<nv.size(); i++){
                if(login_id==nv[i].getuID()){
                    nv_current=nv[i];
                    index_nv = i; 
                    break;
                }
            }
            do{
                displayChucNangNV(nv_current);
                cout << PAD << "NHAP LUA CHON CUA BAN (1-6): ";
                cin>>n;
                while(!(n>=1 && n<=6)){
                    cout << PAD << RED << "-- LUA CHON KHONG HOP LE! --\n" << RESET;
                    cout << PAD << "NHAP LUA CHON CUA BAN (1-6): ";
                    cin>>n;
                }
                switch(n){
                    case 1:
                        cout<<endl;
                        hienthiMenu(thucdon);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 2:
                        cout<<endl;
                        quanlyBanAn(DSban);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 3:
                        cout<<endl;
                        goiMon(DSban, thucdon);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 4:
                        cout<<endl;
                        xuatHoaDonRaFile(DSban);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 5:
                        cout<<endl;
                        nv[index_nv].doimatkhau();
                        capnhatFileNV(nv);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 6:
                        cout<<"\n" << PAD << "--------------- DANG XUAT THANH CONG ---------------\n";
                        cout << PAD; system("pause");
                        system("cls");
                        break;
                }
            }while(n!=6);
        }

        if(login_id>=100000 && login_id<200000){ 
            int n;
            int index_ql=-1;
            QuanLy ql_current;
            for(int i=0;i<ql.size(); i++){
                if(login_id==ql[i].getuID()){
                    ql_current=ql[i];
                    index_ql = i; 
                    break;
                }
            }
            do{
                displayChucNangQL(ql_current);
                cout << PAD << "NHAP LUA CHON CUA BAN (1-8): ";
                cin>>n;
                while(!(n>=1 && n<=8)){
                    cout << PAD << RED << "-- LUA CHON KHONG HOP LE! --\n" << RESET;
                    cout << PAD << "NHAP LUA CHON CUA BAN (1-8): ";
                    cin>>n;
                }
                switch(n){
                    case 1:
                        cout<<endl;
                        hienthiMenu(thucdon);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 2:
                        cout<<endl;
                        quanlyBanAn(DSban);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 3:
                        cout<<endl;
                        goiMon(DSban, thucdon);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 4:
                        cout<<endl;
                        xuatHoaDonRaFile(DSban);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 5:
                        cout<<endl;
                        quanlithucdon(thucdon);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 6:
                        cout<<endl;
                        ql[index_ql].doimatkhau();
                        capnhatFileQL(ql);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 7:
                        cout <<endl;
                        chinhsuaBanAn(DSban);
                        cout<<endl<< PAD <<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 8:
                        cout<<"\n" << PAD << "--------------- DANG XUAT THANH CONG ---------------\n";
                        cout << PAD; system("pause");
                        system("cls");
                        break;
                }
            }while(n!=8);
        }
    }while(true);
    return 0;
}