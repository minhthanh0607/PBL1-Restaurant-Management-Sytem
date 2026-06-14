#include <bits/stdc++.h>
#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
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
enum Kieugioitinh{Nam = 1, Nu = 2};
string nhapMK() {
    char ch;
    string password = "";
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (password.length() > 0) {
                password.pop_back(); // Sửa lại có dấu gạch dưới
                cout << "\b \b";
            }
        } else {
            password += ch;
            cout << "*";
        }
    }
    cout << endl; // Nhập xong tự động xuống dòng cho màn hình đỡ dính chùm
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
        friend void hienthiMenu();
        virtual void thongtin(){
            cout << left << setw(30) << "1. Ho va Ten: " << ten << endl;
            cout << left << setw(30) << "2. Tuoi: " << tuoi << endl;
            cout << left << setw(30) << "3. uID: " << uID << endl;
            cout << left << setw(30) << "4. Gioi tinh: ";
            if(gioitinh == Nam){
                cout <<"Nam" << endl;
            }
            else cout <<"Nu" << endl;
            cout << left << setw(30) << "5. So dien thoai: " << phone << endl;
        }
        void doimatkhau(){
            cout <<"-------------------------------DOI MAT KHAU-------------------------------" << endl;
            string mk;
            int k;
            cout <<"Ban co chac chan muon doi mat khau khong? (1.Dong y, 2.Khong dong y): "; 
            do{
                cin >> k;
                cin.ignore();
                if(k == 1){
                    int n = 3;
                    cout <<"Nhap mat khau cu cua ban: "; mk = nhapMK();
                    while(mk != this->getMK()){
                        n -= 1;
                        if(n <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i > 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            n = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Vui long an 'x' de thoat): ";
                            getline(cin,mk);
                            if(mk == "x") return;
                        }
                        cout <<"Mat khau khong chinh xac. Vui long nhap lai (ban con " << n << " lan thu): ";
                        getline(cin, mk);
                    }
                    string mkmoi, mkxacnhan;
                    cout <<"Nhap mat khau moi: "; mkmoi = nhapMK();
                    cout <<"Xac nhan lai mat khau moi: "; mkxacnhan = nhapMK();
                    if(mkmoi == mkxacnhan){
                        changeMK(mkxacnhan);
                    }
                    else{
                        while(mkmoi != mkxacnhan){
                            cout <<"Mat khau khong khop. Vui long nhap lai!!!" << endl;
                            cout <<"Nhap mat khau moi: "; mkmoi = nhapMK();
                            cout <<"Xac nhan lai mat khau moi: "; mkxacnhan = nhapMK();
                        }
                    }
                    cout <<"---------------------DOI MAT KHAU THANH CONG---------------------" <<endl;
                }
                else if(k == 2){
                    cout <<"Vui long an ENTER de quay lai Menu chuc nang!";
                    getch();
                    return;
                }
                else{
                    cout <<"---------------Thao tac khong hop le----------" << endl;
                    cout <<"Vui long nhap lai (1.Dong y, 2.Khong dong y): ";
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
        friend istream& operator >>(istream&, KhachHang khac);
        KhachHang& operator =(const KhachHang kh1){
            ten = kh1.ten;
            tuoi = kh1.tuoi;
            uID = kh1.uID;
            gioitinh = kh1.gioitinh;
            phone = kh1.phone;
            diem = kh1.diem;
            return *this;
        }
};

class NhanVien : public people{
    private:
        float LuongCoBan;
        int SoCaLamViec;
        bool TrangThaiLamViec;
    public:

};

class QuanLy : public people{
    private:
        float LuongCung;
    public:

};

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
        long long getGiaTien() const    {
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
            TrangThai = (State)1;       // chuyển bàn thành trống
            DHhientai.xoaDonHang();  // vứt bỏ đơn hàng cũ
        }
};

long long dangnhap(vector<KhachHang> khachhang, vector<NhanVien> nhanvien, vector<QuanLy> quanly){
    cout <<"                                      =====================DANG NHAP=====================" << endl;
    long long id;
    string pw;
    int n = 0;
    int k = 3;
    do{
        if(n >= 1){
            cout <<"Ban nhap thong tin khong chinh xac!!! Moi ban nhap lai:" << endl;
        }
        cout <<"Moi ban nhap ID nguoi dung: "; cin >> id;
            cin.ignore();
        cout <<"Moi ban nhap mat khau: "; pw = nhapMK();
        //Nếu id là id của nhân viên => Check nhân viên
        if(id >= 200000 && id <= 299999){
            for(int i = 0; i < nhanvien.size(); i++){
                if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == true){
                    cout <<"=============== Chao " << nhanvien[i].getTen() << " ==============" << endl;
                    return id;
                }
                else if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == false){
                    while(nhanvien[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Neu muon quay lai Menu dang nhap vui long an 'x'): ";
                            pw = nhapMK();
                            if(pw == "x") return 0;
                            else if(nhanvien[i].checkMK(pw) == true){
                                cout <<"=============== Chao " << nhanvien[i].getTen() << " ==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; pw = nhapMK();
                    }
                    cout <<"=============== Chao " << nhanvien[i].getTen() << " ==============" << endl;
                    return id;
                }
            }
        }
        //Nếu id là quản lí => Check quản lí
        else if(id >= 100000 && id <= 199999){
            for(int i = 0; i < quanly.size(); i++){
                if(id == quanly[i].getuID() && quanly[i].checkMK(pw)){
                    cout <<"=============== Chao " << quanly[i].getTen() << " ==============" << endl;
                    return id;
                }
                else if(id == quanly[i].getuID() && quanly[i].checkMK(pw) == false){
                    while(quanly[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Neu muon quay lai Menu dang nhap vui long an 'x'): ";
                            pw = nhapMK();
                            if(pw == "x") return 0;
                            else if(quanly[i].checkMK(pw) == true){
                                cout <<"=============== Chao " << quanly[i].getTen() << " ==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; pw = nhapMK();
                    }
                    cout <<"=============== Chao " << quanly[i].getTen() << " ==============" << endl;
                    return id;
                }
            }
        }
        //Nếu id của Khách hàng => Check khách hàng
        else if(id >= 300000){
            for(int i = 0; i < khachhang.size(); i++){
                if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw)){
                    cout <<"=============== Chao " << khachhang[i].getTen() << " ==============" << endl;
                    return id;
                }
                else if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw) == false){
                    while(khachhang[i].checkMK(pw) == false){
                        k -= 1;
                        if(k <= 0){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan" << endl;
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            k = 2;
                            cout <<"\nDa het thoi gian khoa. Ban co the nhap lai mat khau (Neu muon quay lai Menu dang nhap vui long an 'x'): ";
                            pw = nhapMK();
                            if(pw == "x") return 0;
                            else if(khachhang[i].checkMK(pw) == true){
                                cout <<"=============== Chao " << khachhang[i].getTen() << " ==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; pw = nhapMK();
                    }
                    cout <<"=============== Chao " << khachhang[i].getTen() << " ==============" << endl;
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
    out.close();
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
    out.close();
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
    out.close();
    return true;
}

long long dangky(vector<KhachHang> &kh, vector<NhanVien> &nv, vector<QuanLy> &ql){
    cout<<"                                      ----------------------DANG KI----------------------"<<endl;
    cout<<"                                      Ban muon dang ky tai khoan :\n";
    cout<<"                                      1. Khach hang\n";
    cout<<"                                      2. Nhan vien\n";
    cout<<"                                      3. Quan ly\n";
    int k;string mk;
    do
    {
        cout<<"Vui long chon 1 hoac 2 hoac 3:";
        cin>>k; 
    }while(k!=1 && k!=2 && k!=3);
    if(k==1){
        KhachHang kh_temp;
        if(kh.size() == 0) {
            long long t = 300000;
            kh_temp.setuID(t);
        } else if(kh.size() != 0) {
            long long t= kh[kh.size()-1].getuID() + 1;
            kh_temp.setuID(t);
        }
        cout<<"0.ID dang nhap cua ban la:"<<kh_temp.getuID()<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); kh_temp.setten(a);
        cout<<"2.Nhap tuoi: "; int b;
        cin >> b; kh_temp.settuoi(b);
        cout<<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; kh_temp.setgioitinh((Kieugioitinh)c);
        cout<<"4.Nhap SDT: ";string d;
        cin >> d; kh_temp.setphone(d); cin.ignore();
        cout<<"5.Nhap mat khau: ";
        mk = nhapMK();
        string mk_xacnhan;
        cout <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        while(mk != mk_xacnhan){
            cout <<"Mat khau khong trung khop! Vui long nhap lai: "; mk = nhapMK();
            cout <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        }
        kh_temp.changeMK(mk_xacnhan);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
        ghifileKHACHHANG(kh_temp);
        kh.push_back(kh_temp);
        return kh_temp.getuID();
    }
    if(k==2){
        NhanVien nv_temp;
        bool check = false;
        int n = 0;
        do{
            cout <<"Vui long nhap ma xac thuc (nhap 'x' de thoat): "; string maxacthuc;
            maxacthuc = nhapMK();
            if(maxacthuc == "NV2026"){
                check = true;
            }
            else if(maxacthuc == "x"){
                cout <<"Dang ky that bai." << endl;
                return -1;
            }
            else{
                cout <<"Ma xac thuc khong chinh xac!!! Vui long nhap lai." << endl;
                n++;
                cout <<"Ban chi con " << 3 - n << " lan thu!!!" << endl;
                if(n >= 3){
                    int thoi_gian_khoa = 10;
                    cout <<"Ban da nhap sai qua nhieu lan" << endl;
                    for(int i = thoi_gian_khoa; i >= 0; i--){
                        cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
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
        cout<<"0.ID dang nhap cua ban la:"<<nv_temp.getuID()<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); nv_temp.setten(a);
        cout<<"2.Nhap tuoi: "; int b;
        cin >> b; nv_temp.settuoi(b);
        cout<<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; nv_temp.setgioitinh((Kieugioitinh)c);
        cout<<"4.Nhap SDT: ";string d;
        cin >> d; nv_temp.setphone(d); cin.ignore();
        cout<<"5.Nhap mat khau: ";
        mk = nhapMK();
        string mk_xacnhan;
        cout <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        while(mk != mk_xacnhan){
            cout <<"Mat khau khong trung khop! Vui long nhap lai: "; mk = nhapMK();
            cout <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        }
        nv_temp.changeMK(mk_xacnhan);
        cout<<"-------------------Ban dang ki tai khoan nhan vien thanh cong-------------------\n";
        ghifileNHANVIEN(nv_temp);
        nv.push_back(nv_temp);
        return nv_temp.getuID();
    }
    if(k==3){
        QuanLy ql_temp;
        bool check = false;
        int n = 0;
        do{
            cout <<"Vui long nhap ma xac thuc (nhap 'x' de thoat): "; string maxacthuc;
            maxacthuc = nhapMK();
            if(maxacthuc == "NV2026"){
                check = true;
            }
            else if(maxacthuc == "x"){
                cout <<"Dang ky that bai." << endl;
                return -1;
            }
            else{
                cout <<"Ma xac thuc khong chinh xac!!! Vui long nhap lai." << endl;
                n++;
                cout <<"Ban chi con " << 3 - n << " lan thu!!!" << endl;
                if(n >= 3){
                    int thoi_gian_khoa = 10;
                    cout <<"Ban da nhap sai qua nhieu lan" << endl;
                    for(int i = thoi_gian_khoa; i >= 0; i--){
                        cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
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
        cout<<"0.ID dang nhap cua ban la:"<<ql_temp.getuID()<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: "; string a;
        getline(cin,a); ql_temp.setten(a);
        cout<<"2.Nhap tuoi: "; int b;
        cin >> b; ql_temp.settuoi(b);
        cout<<"3.Nhap gioi tinh(Nam=1/Nu=2): "; int c;
        cin >> c; ql_temp.setgioitinh((Kieugioitinh)c);
        cout<<"4.Nhap SDT: ";string d;
        cin >> d; ql_temp.setphone(d); cin.ignore();
        cout<<"5.Nhap mat khau: ";
        mk = nhapMK();
        string mk_xacnhan;
        cout <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        while(mk != mk_xacnhan){
            cout <<"Mat khau khong trung khop! Vui long nhap lai: "; mk = nhapMK();
            cout <<"Vui long xac nhan lai mat khau: "; mk_xacnhan = nhapMK();
        }
        ql_temp.changeMK(mk_xacnhan);
        cout<<"-------------------Ban dang ki tai khoan quan li thanh cong-------------------\n";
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
    cout<<"                                      +--------------MENU--------------+"<<endl;
	cout<<"                                      |         1. Dang nhap           |"<<endl;
	cout<<"                                      |         2. Dang ky             |"<<endl;
    cout<<"                                      |         3. Thoat phan mem      |"<<endl;
	cout<<"                                      +--------------------------------+"<<endl;
}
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

void quanlithucdon(vector<MonAn> &thucdon){
    int n = 1;
    string ten;
    long long gia;
    MonAn temp;
    int choice;
    cout <<"                                      ---------------- Quan Li Thuc Don ----------------" << endl;
    cout <<"                                        1. Them mon an" << endl;
    cout <<"                                        2. Xoa mon an" << endl;
    cout <<"                                        0. Thoat / Quay lai" << endl;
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
int timeToMinutes(string timeStr) {
    int pos = timeStr.find(':');
    while(pos == string::npos){
        cout <<"Nhap sai dinh dang thoi gian. Vui long nhap lai (hh:mm): ";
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
    // Lôi trực tiếp từng con số ra xài
    int gio = now->tm_hour;   // Lấy giờ (0-23)
    int phut = now->tm_min;   // Lấy phút (0-59)
    int totalMinutes = gio * 60 + phut;
    return minutesToTime(totalMinutes);
}
bool kiemTraGioHopLe(string t) {
    // 1. Độ dài phải chuẩn 5 ký tự
    if (t.length() != 5) return false;
    
    // 2. Ký tự ở giữa (vị trí số 2 trong mảng) bắt buộc phải là dấu ':'
    if (t[2] != ':') return false;
    
    // 3. 4 ký tự còn lại bắt buộc phải là CON SỐ (không được gõ chữ)
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue; // Bỏ qua vị trí dấu ':'
        if (!isdigit(t[i])) return false; // isdigit sẽ check xem có phải số hay không
    }
    
    // 4. Giờ phút phải đúng thực tế
    int h = stoi(t.substr(0, 2));
    int m = stoi(t.substr(3, 2));
    if (h < 0 || h > 23 || m < 0 || m > 59) return false;
    
    return true; // Vượt qua 4 ải trên thì 100% là giờ chuẩn!
}
void quanlyBanAn(vector<BanAn> &banan){
    docfileBanAn(banan);
    int choice = -1; // Đặt bừa 1 số khác 0 để nó chui vô được vòng while

    while(choice != 0){
        system("cls"); // Chạy xong mỗi vòng thì xóa màn hình in lại Menu cho đẹp
        cout <<"                                      ------------------ Quan Ly Ban An ------------------" << endl;
        cout <<"                                      1. Xep ban tai cho." << endl;
        cout <<"                                      2. Nhan lich dat truoc." << endl;
        cout <<"                                      3. Cap nhat trang thai ban." << endl;
        cout <<"                                      4. Huy lich dat ban." << endl;
        cout <<"                                      0. Thoat / Quay lai." << endl;
        cout <<"                                      ----------------------------------------------------" << endl;
        cout <<"Nhap lua chon cua ban: "; cin >> choice;

        switch(choice){
            case 1:{
                system("cls");
                int ThoiGianVao = timeToMinutes(getRealTime());
                int ThoiGianRa = ThoiGianVao + 150;
                cout <<"Hien tai la: " << getRealTime() << endl;
                cout <<"-------------------- Xep Ban Tai Cho --------------------" << endl;
                cout <<"---------------- Danh Sach Ban An Con Trong -------------" << endl;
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
                            cout << GREEN << " - Ban " << it->getSoBan() << " (Suc chua: " << it->getSucChua() << " Nguoi)" << RESET << endl;
                        }
                    }
                }
                int SoBan;
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout <<"\nKhach hang ngoi ban nao? (Nhap so ban, Nhan 0 de huy): "; cin >> SoBan;
                    if(SoBan == 0) break; // Khúc ni cho người ta đường lui nếu lỡ bấm lộn
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                            cout << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break;
                string GioVao, TenKhachHang, SDT;
                ThongTinDatBan khach_moi;
                cout <<"Nhap ten cua Khach Hang: "; cin.ignore(); getline(cin,TenKhachHang); // <--- VÁ LỖI TRÔI LỆNH
                cout <<"Nhap SDT cua Khach Hang: "; getline(cin,SDT);
                khach_moi.TenKhachHang = TenKhachHang;
                khach_moi.SDT = SDT;
                khach_moi.GioDatBan = getRealTime();
                
                it_ban->themKhachDatTruoc(khach_moi);
                it_ban->setTrangThai(DangCoKhach);
                ghifileBanAn(banan);
                cout << GREEN << "====== DA XEP BAN THANH CONG! ======" << RESET << endl;
                system("pause"); // Dừng màn hình lại cho người ta đọc chữ đã rồi hẵng qua vòng mới
                break;
            }
            case 2:{
                system("cls");
                cout <<"-------------------- NHAN LICH DAT BAN TRONG NGAY --------------------" << endl;
                // ... (Phần hiển thị khung giờ trống của mi y nguyên, ta không đụng vô) ...
                cout << left << setw(22) << "SO BAN (SUC CHUA)" << "| KHUNG GIO CON TRONG (17:00 -> 23:00)" << endl;
                cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;
                
                int GioMoCua = timeToMinutes("17:00");   
                int GioDongCua = timeToMinutes("23:00"); 

                for(auto it = banan.begin(); it != banan.end(); it++){
                    string tenBan = "Ban " + to_string(it->getSoBan()) + " (" + to_string(it->getSucChua()) + " Nguoi)";
                    cout << left << setw(22) << tenBan << "| ";
                    vector<ThongTinDatBan> DSdattruoc = it->getdsGioDat();

                    sort(DSdattruoc.begin(), DSdattruoc.end(), [](const ThongTinDatBan& a, const ThongTinDatBan& b) {
                        return a.GioDatBan < b.GioDatBan; 
                    });

                    int thoiGianHienTai = GioMoCua;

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
                cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;

                int banChon;
                string GioDat_Moi, TenKhach_Moi, SDT_Moi;
                
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout << "\nNhap So Ban khach muon dat (Nhan 0 de Huy/Quay lai): "; cin >> banChon;
                    if(banChon == 0) break;
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == banChon){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout <<"So ban khong ton tai! Vui long nhap lai!" << endl;
                    }
                    else break;
                }
                if(banChon == 0) break;

                cout << "Nhap Gio khach den (hh:mm): "; cin >> GioDat_Moi;
                while(!kiemTraGioHopLe(GioDat_Moi)){
                    cout << RED << "Gio khong hop le hoac sai dinh dang! Vui long nhap lai (hh:mm): " << RESET;
                    cin >> GioDat_Moi;
                }
                int GioMoi_Vao = timeToMinutes(GioDat_Moi);
                int GioMoi_Ra = GioMoi_Vao + 150;
                if(GioMoi_Vao < GioMoCua || GioMoi_Ra > GioDongCua) {
                    cout << RED << "Gio dat nam ngoai thoi gian hoat dong (17:00 - 23:00) hoac khach ngoi qua gio dong cua!" << RESET << endl;
                    system("pause");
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
                    cout << RED << "Khung gio nay bi trung voi khach khac! Vui long chon gio/ban khac." << RESET << endl;
                }
                else {
                    cout << "Nhap Ten khach hang: "; cin.ignore(); getline(cin, TenKhach_Moi);
                    cout << "Nhap So dien thoai: "; cin >> SDT_Moi;

                    ThongTinDatBan khach_moi;
                    khach_moi.GioDatBan = GioDat_Moi;
                    khach_moi.TenKhachHang = TenKhach_Moi;
                    khach_moi.SDT = SDT_Moi;

                    it_ban->themKhachDatTruoc(khach_moi);
                    ghifileBanAn(banan);
                    cout << GREEN << "------ DA DAT BAN THANH CONG! ------" << RESET << endl;
                }
                system("pause");
                break;
            }
            case 3:{
                system("cls");
                int SoBan;
                cout <<"--------- CAP NHAT TRANG THAI BAN AN --------" << endl;
                cout <<"Nhap so ban ma ban muon chinh sua (Nhap '0' de Huy/Quay lai): "; cin >> SoBan;
                if(SoBan == 0) break;
                bool check = false;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    if(it->getSoBan() == SoBan){
                        int trangthai;
                        cout <<"Nhap trang thai ban muon cap nhat cho Ban so " << SoBan <<": (1.Trong, 2. Dang Co Khach, 0. Huy/Quay lai) "; cin >> trangthai;
                        if(trangthai == 0){
                            cout <<"----- CAP NHAT TRANG THAI KHONG THANH CONG! -----\n";
                            check = true;
                            break;
                        }
                        it->setTrangThai((State)trangthai);
                        check = true;
                    }
                }
                while(!check){
                    cout <<"So ban khong ton tai!" << endl;
                    cout <<"Vui long nhap lai so ban (nhap 0 de huy): "; cin >> SoBan;
                    if(SoBan == 0) break;

                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            int trangthai;
                            cout <<"Nhap trang thai ban muon cap nhat cho Ban so " << SoBan <<": (1.Trong, 2. Dang Co Khach, 0. Huy/Quay lai) "; cin >> trangthai;
                            if(trangthai == 0){
                                cout <<"----- CAP NHAT TRANG THAI KHONG THANH CONG! -----\n";
                                break;
                            }
                            it->setTrangThai((State)trangthai);
                            check = true;
                        }
                    }
                }
                ghifileBanAn(banan); // Lưu file sau khi cập nhật
                system("pause");
                break;
            }
            case 4:{
                system("cls");
                cout <<"--------------------- HUY LICH DAT BAN TRONG NGAY --------------------" << endl;
                // ... (Phần hiển thị khung giờ trống của mi y nguyên, ta không đụng vô) ...
                cout << left << setw(22) << "SO BAN (SUC CHUA)" << "| KHUNG GIO DA DAT (17:00 -> 23:00)" << endl;
                cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;
                
                int GioMoCua = timeToMinutes("17:00");   
                int GioDongCua = timeToMinutes("23:00"); 

                for(auto it = banan.begin(); it != banan.end(); it++){
                    string tenBan = "Ban " + to_string(it->getSoBan()) + " (" + to_string(it->getSucChua()) + " Nguoi)";
                    cout << left << setw(22) << tenBan << "| ";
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
                cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;
                int SoBan;
                auto it_ban = banan.end();
                
                // BƯỚC 1: TÌM BÀN (Có lối thoát an toàn)
                while(it_ban == banan.end()){
                    cout << "\nNhap So Ban khach muon xoa lich (Nhan 0 de huy): "; cin >> SoBan;
                    if(SoBan == 0) break; // Bấm 0 là thoát liền
                    
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break; // Thoát hẳn khỏi case 4

                // BƯỚC 2: TÌM GIỜ VÀ XÓA
                string GioVao;
                bool xoaThanhCong = false;
                vector<ThongTinDatBan>& listDatBan = it_ban->getdsGioDat(); // Lấy mảng gốc ra bằng dấu &
                
                while(!xoaThanhCong){
                    cout << "Nhap gio ma ban muon xoa o Ban " << SoBan << " (hh:mm. Nhap '0' de huy): ";
                    cin >> GioVao;
                    if(GioVao == "0") break;

                    // Nhập xong là đưa qua máy quét an ninh liền
                    if(!kiemTraGioHopLe(GioVao)){
                        cout << RED << "Gio khong hop le hoac sai dinh dang!" << RESET << endl;
                        continue; // Bỏ qua khúc dưới, quay lại đầu vòng while bắt nhập lại
                    }

                    // Dò tìm trong mảng
                    for(auto it_dat = listDatBan.begin(); it_dat != listDatBan.end(); it_dat++){
                        if(timeToMinutes(it_dat->GioDatBan) == timeToMinutes(GioVao)){
                            listDatBan.erase(it_dat);
                            xoaThanhCong = true;
                            break; // Xóa xong phải break vòng for ngay lập tức
                        }
                    }

                    // Báo cáo kết quả
                    if(xoaThanhCong){
                        ghifileBanAn(banan); // Xóa xong lưu file luôn
                        cout << GREEN << "--- DA XOA LICH DAT BAN LUC " << GioVao << " THANH CONG! ---" << RESET << endl;
                    } else {
                        cout << RED << "Khong tim thay lich dat nao vao luc " << GioVao << " o Ban so " << SoBan << RESET << endl;
                        cout << "Vui long kiem tra lai khung gio!" << endl;
                        // Vòng lặp sẽ tự động quay lại hỏi "Nhap gio ma ban muon xoa..."
                    }
                }
                system("pause");
                break; // Chốt chặn cuối case 4
            }
        }
    }
}

void chinhsuaBanAn(vector<BanAn> &banan){
    bool check = false;
    int n = 0;
    // --- PHẦN XÁC THỰC GIỮ NGUYÊN ---
    do{
        cout <<"Vui long nhap ma xac thuc (nhap 'x' de thoat): "; string maxacthuc;
        maxacthuc = nhapMK();
        if(maxacthuc == "NV2026"){
            check = true;
        }
        else if(maxacthuc == "x"){
            cout <<"Dang ky that bai." << endl;
            return;
        }
        else{
            cout <<"Ma xac thuc khong chinh xac!!! Vui long nhap lai." << endl;
            n++;
            cout <<"Ban chi con " << 3 - n << " lan thu!!!" << endl;
            if(n >= 3){
                int thoi_gian_khoa = 10;
                cout <<"Ban da nhap sai qua nhieu lan" << endl;
                for(int i = thoi_gian_khoa; i >= 0; i--){
                    cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                    this_thread::sleep_for(seconds(1));
                }
                n = 0;
            }
        }
    }while(check == false);

    // --- BẮT ĐẦU VÒNG LẶP MENU ---
    int chon = -1; // Đặt biến khác 0 để chui vô vòng while
    while(chon != 0){
        system("cls");
        cout <<"                                      ---------------- CHINH SUA BAN AN ----------------" << endl;
        cout <<"                                                     1. Them ban an                   " << endl;
        cout <<"                                                     2. Xoa ban an                    " << endl;
        cout <<"                                                     3. Chinh sua suc chua            " << endl;
        cout <<"                                                     4. Dat lai lich dat ban          " << endl;
        cout <<"                                                     0. Thoat / Quay lai              " << endl;
        cout <<"                                      --------------------------------------------------" << endl;
        
        cout <<"Nhap lua chon cua ban: "; cin >> chon;
        
        switch(chon){
            case 1:{
                system("cls");
                cout <<"--------------- THEM BAN AN ---------------" << endl;
                int stt = 0;
                int SucChua;
                BanAn banan_moi;
                stt = banan.size() + 1;
                cout <<"So thu tu ban moi se la: " << stt << endl;
                cout <<"Nhap suc chua cua ban so " << stt << ": "; cin >> SucChua;
                
                banan_moi.setSoBan(stt);
                banan_moi.setSucChua(SucChua);
                banan_moi.setTrangThai(Trong);
                banan.push_back(banan_moi);
                ghifileBanAn(banan);
                
                cout << GREEN <<"-------------- DA THEM BAN AN THANH CONG -------------" << RESET << endl;
                system("pause");
                break;      
            }
            case 2:{
                system("cls");
                cout <<"--------------- XOA BAN AN ----------------" << endl;
                cout <<"------------ DANH SACH BAN AN -------------" << endl;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    cout <<"Ban " << it->getSoBan() << " | Suc chua: " << it->getSucChua() << endl;
                }
                int SoBan;
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout <<"\nNhap so ban ban muon xoa (Nhan 0 de huy): "; cin >> SoBan;
                    if(SoBan == 0) break; 
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break;
                
                // Xóa và dồn bàn
                banan.erase(it_ban);
                for(int i = 0; i < banan.size(); i++){
                    banan[i].setSoBan(i + 1); 
                }
                ghifileBanAn(banan);
                
                cout << GREEN << "------ DA XOA BAN VA CAP NHAT LAI SO BAN THANH CONG! ------" << RESET << endl;
                system("pause");
                break;
            }
            case 3:{
                system("cls");
                cout <<"--------------- CHINH SUA SUC CHUA ----------------" << endl;
                for(auto it = banan.begin(); it != banan.end(); it++){
                    cout <<"Ban " << it->getSoBan() << " | Suc chua: " << it->getSucChua() << endl;
                }
                int SoBan;
                auto it_ban = banan.end();
                while(it_ban == banan.end()){
                    cout <<"\nNhap so ban ban muon chinh sua (Nhan 0 de huy): "; cin >> SoBan;
                    if(SoBan == 0) break; 
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        if(it->getSoBan() == SoBan){
                            it_ban = it;
                            break;
                        }
                    }
                    if(it_ban == banan.end()){
                        cout << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
                    }
                }
                if(SoBan == 0) break;
                
                int SucChua;
                cout <<"Nhap suc chua moi cho Ban " << SoBan << ": "; cin >> SucChua;
                it_ban->setSucChua(SucChua);
                ghifileBanAn(banan);
                
                cout << GREEN << "------ DA CHINH SUA SUC CHUA THANH CONG! ------" << RESET << endl;
                system("pause");
                break; // Hồi nãy mi quên chữ break ở đây nè cha!
            }
            case 4:{
                system("cls");
                cout <<"------------- DAT LAI LICH DAT BAN --------------" << endl;
                bool xacThucXoa = false;
                int saiPass = 0;
                
                do{
                    cout <<"Vui long nhap ma xac thuc de truy cap chuc nang 'Dat lai lich dat ban' (nhap 'x' de thoat): "; 
                    string maxacthuc;
                    maxacthuc = nhapMK();
                    if(maxacthuc == "NV2026"){
                        xacThucXoa = true;
                    }
                    else if(maxacthuc == "x"){
                        cout <<"Huy thao tac!" << endl;
                        break; // Thoát khỏi do-while xác thực
                    }
                    else{
                        cout << RED << "Ma xac thuc khong chinh xac!!! Vui long nhap lai." << RESET << endl;
                        saiPass++;
                        cout <<"Ban chi con " << 3 - saiPass << " lan thu!!!" << endl;
                        if(saiPass >= 3){
                            int thoi_gian_khoa = 10;
                            cout <<"Ban da nhap sai qua nhieu lan. ";
                            for(int i = thoi_gian_khoa; i >= 0; i--){
                                cout <<"\rVui long thu lai sau: " << i << " giay..." << flush;
                                this_thread::sleep_for(seconds(1));
                            }
                            saiPass = 0;
                            cout << endl;
                        }
                    }
                }while(!xacThucXoa);

                if(!xacThucXoa) {
                    system("pause");
                    break; // Nếu nhập 'x' thoát ngang thì phải break khỏi case 4
                }

                int xacNhan; // Biến để lấy câu trả lời
                cout << RED <<"\nBan co chac chan muon XOA TAT CA LICH DAT BAN KHONG? (1. CO, 0. KHONG): " << RESET;
                cin >> xacNhan; // Vá cái lỗi không chịu hỏi ý kiến khách ở đây
                
                if(xacNhan == 1){
                    for(auto it = banan.begin(); it != banan.end(); it++){
                        it->getdsGioDat().clear();
                        it->setTrangThai(Trong); // Xóa lịch thì reset luôn trạng thái thành Trống cho sạch
                    }
                    ghifileBanAn(banan);
                    cout << GREEN << "------ DA XOA TAT CA LICH DAT BAN ------" << RESET << endl;
                } else {
                    cout << "------ DA HUY THAO TAC XOA ------" << endl;
                }
                
                system("pause");
                break;
            }
            case 0:
                break;
            default:
                cout << RED << "Lua chon khong hop le. Vui long chon lai!" << RESET << endl;
                system("pause");
                break;
        }
    }
}

void goiMon(vector<BanAn> &DSban, const vector<MonAn> &thucdon){
    int soban;
    cout << "\n                                      --------------- CHUC NANG GOI MON ---------------\n";
    auto it_ban = DSban.end();
    while(it_ban == DSban.end()){
        cout << "Nhap so ban muon goi mon (Nhan 0 de huy): "; cin >> soban;
        if (soban == 0) return;
        for(auto it = DSban.begin(); it != DSban.end(); it++){
            if(it->getSoBan() == soban){
                it_ban = it;
                break;
            }
        }
        if(it_ban == DSban.end()) cout << RED << "So ban khong ton tai!" << RESET << endl;
    }

    it_ban->setTrangThai(DangCoKhach);
    ghifileBanAn(DSban);
    
    // Hiển thị Menu 
    hienthiMenu(thucdon);
    
    string luachon;
    int soLuong; // Biến mới để hứng số lượng món
    
    cout << "\n*** BAT DAU GOI MON CHO BAN SO " << soban << " ***\n";
    
    while(true){
        cout << "Nhap ID mon an (Nhap 'x' hoac 'X' de dung): ";
        cin >> luachon;
        
        if(luachon == "x" || luachon == "X"){
            break; 
        }
        
        try {
            int idMon = stoi(luachon); 
            bool timThay = false;
            
            for(auto it = thucdon.begin(); it != thucdon.end(); it++){
                if(it->getIDMon() == idMon){
                    timThay = true;
                    cout << " -> Nhap so luong cho mon [" << it->getTenMon() << "]: ";
                    cin >> soLuong;
                    
                    if (soLuong > 0) {
                        // Vòng lặp đẩy món vào đơn hàng tương ứng với số lượng
                        for (int k = 0; k < soLuong; k++) {
                    DSban[soban-1].goiMonChoBan(*it);
                        }
                        cout << " ===> Da them " << soLuong << " phan [" << it->getTenMon() << "] vao ban " << soban << "!\n\n";
                    } else {
                        cout << " ===> Loi: So luong phai lon hon 0!\n\n";
                    }
                    break;
                }
            }
            if(!timThay){
                cout << " ===> Khong tim thay mon an co ID: " << idMon << " trong thuc don!\n\n";
            }
        } 
        catch (const invalid_argument& e) {
            cout << " ===> Loi: Vui long chi nhap ID (so) hoac chu 'x' de thoat!\n\n";
        }
    }
    
    cout << "\n=> Goi mon hoan tat cho ban so " << soban << "!\n";
    cout << "=> Tong tien tam tinh hien tai: " 
         << formatMoney(DSban[soban-1].getDonHang().getTongGiaTien()) << " VND\n";
}

void xuatHoaDonRaFile(vector<BanAn> &DSban) {
    int soban;
    cout << "\n                                      ------------- THANH TOAN VA XUAT BILL -------------\n";
    
    if(DSban.empty()) {
        cout << "=> He thong chua co du lieu ban an!\n";
        return;
    }

    cout << "Nhap so ban muon thanh toan: ";
    
    auto it_ban = DSban.end();
    while(it_ban == DSban.end()){
        cout <<"\nKhach hang ngoi ban nao? (Nhap so ban, Nhan 0 de huy): "; cin >> soban;
        if(soban == 0) return; // Khúc ni cho người ta đường lui nếu lỡ bấm lộn
        for(auto it = DSban.begin(); it != DSban.end(); it++){
            if(it->getSoBan() == soban){
                it_ban = it;
                break;
            }
        }
        if(it_ban == DSban.end()){
            cout << RED << "So ban khong ton tai! Vui long nhap lai!" << RESET << endl;
        }
    }

    // Lấy tham chiếu trực tiếp đến bàn để sửa dữ liệu
    BanAn &banChon = DSban[soban - 1];

    // Kiểm tra xem bàn có đang trống không
    if (banChon.getTrangThai() == Trong || banChon.getTrangThai() == BAOTRI) {
        cout << "=> Ban so " << soban << " hien dang TRONG, khong co hoa don de thanh toan!\n";
        return;
    }

    DonHang dh = banChon.getDonHang();
    vector<MonAn> dsMon = dh.getDanhsachMonAn();

    if (dsMon.empty()) {
        cout << "=> Ban so " << soban << " dang co khach nhung chua goi mon nao!\n";
        banChon.donBan(); 
        return;
    }

    string tenFile = "HoaDon_Ban_" + to_string(soban) + ".txt";
    ofstream fileOut;
    fileOut.open(tenFile, ios::out);

    if (!fileOut.is_open()) {
        cout << "=> Loi: Khong the tao duoc file hoa don!\n";
        return;
    }

    string pad = "                              "; 
    int width = 52; 
    
    fileOut << "\n";
    fileOut << pad << setfill('=') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << pad << "|               NHA HANG DANG CAP                  |\n";
    fileOut << pad << "|               HOA DON THANH TOAN                 |\n";
    fileOut << pad << setfill('=') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    
    fileOut << pad << "  Ban so: " << soban << "\n";
    fileOut << pad << setfill('-') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    
    fileOut << pad << left << setw(30) << "  Ten Mon" 
         << right << setw(5) << "SL" 
            << right << setw(17) << "Thanh Tien" << "\n";
    fileOut << pad << setfill('-') << setw(width) << "" << endl;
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
            int maxLen = 25; // Giới hạn số ký tự mỗi dòng

            if (tenMon.length() <= maxLen) {
                // Nếu ngắn hơn 25 ký tự thì in bình thường trên 1 dòng
                fileOut << pad << "  " << left << setw(28) << tenMon 
                        << right << setw(5) << soLuongGop 
                        << right << setw(17) << formatMoney(thanhTien) + "d" << "\n";
            } else {
                // Nếu quá 25 ký tự, tìm khoảng trắng gần nhất để cắt (không bị đứt chữ)
                int spacePos = tenMon.find_last_of(" ", maxLen);
                if (spacePos == string::npos || spacePos == 0) spacePos = maxLen; 

                string dong1 = tenMon.substr(0, spacePos);
                string phanConLai = tenMon.substr(spacePos + 1); 

                // In dòng 1 (Tên món phần đầu + SL + Tiền)
                fileOut << pad << "  " << left << setw(28) << dong1 
                        << right << setw(5) << soLuongGop 
                        << right << setw(17) << formatMoney(thanhTien) + "d" << "\n";

                // Vòng lặp in các dòng tiếp theo (chỉ in chữ, phần SL và Tiền để trống)
                while (phanConLai.length() > 0) {
                    int nextCut = phanConLai.length();
                    // Nếu phần dư vẫn dài hơn 25, lại tiếp tục cắt ở khoảng trắng
                    if (phanConLai.length() > maxLen) {
                        nextCut = phanConLai.find_last_of(" ", maxLen);
                        if (nextCut == string::npos || nextCut == 0) nextCut = maxLen;
                    }
                    
                    string dongTiep = phanConLai.substr(0, nextCut);
                    if (nextCut < phanConLai.length()) {
                        phanConLai = phanConLai.substr(nextCut + 1);
                    } else {
                        phanConLai = ""; // Hết chữ thì dừng vòng lặp
                    }
                    fileOut << pad << "    " << left << setw(26) << dongTiep << "\n";
                }
            }
        }
    }

    fileOut << pad << setfill('-') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << pad << left << setw(35) << "  TONG CONG: " 
            << right << setw(17) << formatMoney(dh.getTongGiaTien()) + "d" << "\n";
    fileOut << pad << setfill('=') << setw(width) << "" << endl;
    fileOut << setfill(' ');
    fileOut << pad << "          CAM ON QUY KHACH VA HEN GAP LAI!          \n";
    fileOut << pad << setfill('=') << setw(width) << "" << endl;
    
    fileOut.close();
    banChon.donBan();
    ghifileBanAn(DSban);
    cout << "\n=> Da thanh toan va in hoa don ra file [" << tenFile << "] thanh cong!\n";
    cout << "=> Ban so " << soban << " da duoc don dep ve trang thai TRONG.\n";
}

void displayChucNangKH(KhachHang kh){
    system("cls");
    cout<<"                                                            "<<kh.getTen()<<" - "<<kh.getuID()<<endl;
    cout<<"                              +---------------------------------CHUC NANG KHACH HANG-------------------------------+"<<endl;
    cout<<"                              |                               1.Hien thi MENU                                      |"<<endl;
    cout<<"                              |                               2.Doi mat khau                                       |"<<endl;
    cout<<"                              |                               3.Dang xuat                                          |"<<endl;
    cout<<"                              +------------------------------------------------------------------------------------+"<<endl;
}

void displayChucNangNV(NhanVien nv){
    system("cls");
    cout<<"                                                            "<<nv.getTen()<<"-"<<nv.getuID()<<endl;
    cout<<"                              +---------------------------------CHUC NANG NHAN VIEN--------------------------------+"<<endl;
    cout<<"                              |                               1.Hien thi MENU                                      |"<<endl;
    cout<<"                              |                               2.Quan ly ban an                                     |"<<endl;
    cout<<"                              |                               3.Goi mon                                            |"<<endl;
    cout<<"                              |                               4.Thanh toan & xuat hoa don                          |"<<endl;
    cout<<"                              |                               5.Doi mat khau                                       |"<<endl;
    cout<<"                              |                               6.Dang xuat                                          |"<<endl;
    cout<<"                              +------------------------------------------------------------------------------------+"<<endl;
}

void displayChucNangQL(QuanLy ql){
    system("cls");
    cout<<"                                                            "<<ql.getTen()<<"-"<<ql.getuID()<<endl;
    cout<<"                              +---------------------------------CHUC NANG QUAN LY----------------------------------+"<<endl;
    cout<<"                              |                               1.Hien thi MENU                                      |"<<endl;
    cout<<"                              |                               2.Quan ly ban an                                     |"<<endl;
    cout<<"                              |                               3.Goi mon                                            |"<<endl;
    cout<<"                              |                               4.Thanh toan & xuat hoa don                          |"<<endl;
    cout<<"                              |                               5.Quan ly thuc don                                   |"<<endl;
    cout<<"                              |                               6.Doi mat khau                                       |"<<endl;
    cout<<"                              |                               7.Chinh sua ban an                                   |"<<endl;
    cout<<"                              |                               8.Dang xuat                                          |"<<endl;
    cout<<"                              +------------------------------------------------------------------------------------+"<<endl;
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
    long long login_id;
    do{
        firstdisplay();
        int k;
        cout<<"                                     NHAP LUA CHON CUA BAN (1 HOAC 2 HOAC 3): ";
        cin>>k;
        while(!(k>=1 && k<=3)){
            cout<<"                                   --LUA CHON KHONG HOP LE. VUI LONG NHAP LAI--";
            cout<<"                                     NHAP LUA CHON CUA BAN (1 HOAC 2 HOAC 3): ";
            cin>>k;
        }
        if(k==1){
            login_id=dangnhap(kh,nv,ql);
        }
        if(k==2){
            login_id=dangky(kh, nv, ql);
        }
        if(k==3){
            cout<<"\n                             ----------------------KET THUC-----------------------\n";
            system("pause");
            return 0;
        }
        this_thread::sleep_for(seconds(3));
        if(login_id>=300000){ //khach hang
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
                cout<<"                                     NHAP LUA CHON CUA BAN (1-3): ";
                cin>>n;
                while(!(n>=1 && n<=3)){
                    cout<<"                                   --LUA CHON KHONG HOP LE. VUI LONG NHAP LAI--";
                    cout<<"                                     NHAP LUA CHON CUA BAN (1-3): ";
                    cin>>n;
                }
                switch(n){
                    case 1:
                        cout<<endl;
                        hienthiMenu(thucdon);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 2:
                        cout<<endl;
                        kh[index_kh].doimatkhau();
                        capnhatFileKH(kh);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 3:
                        cout<<"\n                             ----------------------DANG XUAT THANH CONG-----------------------\n";
                        system("pause");
                        break;
                }
            } while(n!=3);
        }

        if(login_id<300000 && login_id>=200000){ //nhan vien
            int n;
            int index_nv=-1;
            NhanVien nv_current;
            for(int i=0;i<nv.size(); i++){
                if(login_id==nv[i].getuID()){
                    nv_current=nv[i];
                    index_nv = i; // Lưu lại vị trí của nhân viên hiện tại trong vector nv để tiện cho việc cập nhật mật khẩu sau này
                    break;
                }
            }
            do{
                displayChucNangNV(nv_current);
                cout<<"                                     NHAP LUA CHON CUA BAN (1-6): ";
                cin>>n;
                while(!(n>=1 && n<=6)){
                    cout<<"                                   --LUA CHON KHONG HOP LE. VUI LONG NHAP LAI--";
                    cout<<"                                     NHAP LUA CHON CUA BAN (1-6): ";
                    cin>>n;
                }
                switch(n){
                    case 1:
                        cout<<endl;
                        hienthiMenu(thucdon);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 2:
                        cout<<endl;
                        quanlyBanAn(DSban);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 3:
                        cout<<endl;
                        goiMon(DSban, thucdon);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 4:
                        cout<<endl;
                        xuatHoaDonRaFile(DSban);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 5:
                        cout<<endl;
                        nv[index_nv].doimatkhau();
                        capnhatFileNV(nv);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 6:
                        cout<<"\n                             ----------------------DANG XUAT THANH CONG-----------------------\n";
                        system("pause");
                        break;
                }
            }while(n!=6);
        }

        if(login_id>=100000 && login_id<200000){ //quan ly
            int n;
            int index_ql=-1;
            QuanLy ql_current;
            for(int i=0;i<ql.size(); i++){
                if(login_id==ql[i].getuID()){
                    ql_current=ql[i];
                    index_ql = i; // Lưu lại vị trí của nhân viên hiện tại trong vector nv để tiện cho việc cập nhật mật khẩu sau này
                    break;
                }
            }
            do{
                displayChucNangQL(ql_current);
                cout<<"                                     NHAP LUA CHON CUA BAN (1-8): ";
                cin>>n;
                while(!(n>=1 && n<=8)){
                    cout<<"                                   --LUA CHON KHONG HOP LE. VUI LONG NHAP LAI--";
                    cout<<"                                     NHAP LUA CHON CUA BAN (1-8): ";
                    cin>>n;
                }
                switch(n){
                    case 1:
                        cout<<endl;
                        hienthiMenu(thucdon);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 2:
                        cout<<endl;
                        quanlyBanAn(DSban);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 3:
                        cout<<endl;
                        goiMon(DSban, thucdon);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 4:
                        cout<<endl;
                        xuatHoaDonRaFile(DSban);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 5:
                        cout<<endl;
                        quanlithucdon(thucdon);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..."<<endl;
                        getch();
                        break;
                    case 6:
                        cout<<endl;
                        ql[index_ql].doimatkhau();
                        capnhatFileQL(ql);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 7:
                        cout <<endl;
                        chinhsuaBanAn(DSban);
                        cout<<endl<<"Nhan PHIM BAT KY de quay lai man hinh chuc nang..." <<endl;
                        getch();
                        break;
                    case 8:
                        cout<<"\n                             ----------------------DANG XUAT THANH CONG-----------------------\n";
                        system("pause");
                        break;
                }
            }while(n!=8);
        }
    }while(true);
    return 0;
}