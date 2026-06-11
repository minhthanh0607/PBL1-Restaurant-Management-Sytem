#include <bits/stdc++.h>
#include <math.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <chrono>
#include <conio.h>
#include <sstream> //để dùng stringstream
using namespace std;
using namespace std::chrono;

enum Kieugioitinh{Nam = 1, Nu = 2};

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
        Kieugioitinh getGioitinh(){
            return gioitinh;
        }
        string getPhone(){
            return phone;
        }
        string getMK(){
            return password;
        }
        long long getuID(){
            return uID;
        }
        bool checkMK(string mk){
            return password == mk;
        }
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
                    cout <<"Nhap mat khau cu cua ban: "; getline(cin,mk);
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
                    cout <<"Nhap mat khau moi: "; getline(cin,mkmoi);
                    cout <<"Xac nhan lai mat khau moi: "; getline(cin,mkxacnhan);
                    if(mkmoi == mkxacnhan){
                        changeMK(mkxacnhan);
                    }
                    else{
                        while(mkmoi != mkxacnhan){
                            cout <<"Mat khau khong khop. Vui long nhap lai!!!" << endl;
                            cout <<"Nhap mat khau moi: "; getline(cin,mkmoi);
                            cout <<"Xac nhan lai mat khau moi: "; getline(cin,mkxacnhan);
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
        float GiaTien;
    public:
};

long long dangnhap(vector<KhachHang> khachhang, vector<NhanVien> nhanvien, vector<QuanLy> quanly){
    cout <<"=====================DANG NHAP=====================" << endl;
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
        cout <<"Moi ban nhap mat khau: "; getline(cin,pw);
        //Nếu id là id của nhân viên => Check nhân viên
        if(id >= 200000 && id <= 299999){
            for(int i = 0; i < nhanvien.size(); i++){
                if(id == nhanvien[i].getuID() && nhanvien[i].checkMK(pw) == true){
                    cout <<"===============Chao " << nhanvien[i].getTen() << "==============" << endl;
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
                            getline(cin,pw);
                            if(pw == "x") return 0;
                            else if(nhanvien[i].checkMK(pw) == true){
                                cout <<"===============Chao mung " << nhanvien[i].getTen() << "==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; getline(cin,pw);
                    }
                    cout <<"===============Chao " << nhanvien[i].getTen() << "==============" << endl;
                    return id;
                }
            }
        }
        //Nếu id là quản lí => Check quản lí
        else if(id >= 100000 && id <= 199999){
            for(int i = 0; i < quanly.size(); i++){
                if(id == quanly[i].getuID() && quanly[i].checkMK(pw)){
                    cout <<"===============Chao" << quanly[i].getTen() << "==============" << endl;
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
                            getline(cin,pw);
                            if(pw == "x") return 0;
                            else if(quanly[i].checkMK(pw) == true){
                                cout <<"===============Chao mung" << quanly[i].getTen() << "==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; getline(cin,pw);
                    }
                    cout <<"===============Chao" << quanly[i].getTen() << "==============" << endl;
                    return id;
                }
            }
        }
        //Nếu id của Khách hàng => Check khách hàng
        else if(id >= 300000){
            for(int i = 0; i < khachhang.size(); i++){
                if(id == khachhang[i].getuID() && khachhang[i].checkMK(pw)){
                    cout <<"===============Chao" << khachhang[i].getTen() << "==============" << endl;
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
                            getline(cin,pw);
                            if(pw == "x") return 0;
                            else if(khachhang[i].checkMK(pw) == true){
                                cout <<"===============Chao mung" << khachhang[i].getTen() << "==============" << endl;
                                return id;
                            }
                        }
                        cout <<"Ban da nhap sai mat khau!!! Moi ban nhap lai." << endl;
                        cout <<"Ban chi con " << k <<" lan thu!!!" << endl;
                        cout <<"Moi ban nhap lai mat khau: "; getline(cin,pw);
                    }
                    cout <<"===============Chao mung" << khachhang[i].getTen() << "==============" << endl;
                    return id;
                }
            }
        }
        n++;
    }while(n >= 1);
    return 0;
}

void ghifileKHACHHANG(KhachHang &kh){
    ifstream in;
    ofstream out;
    out.open("khachhang.txt", ios::app);
    if(out.is_open()){
        out<<kh.getuID() <<"|"<<kh.getTen()<<"|"<<kh.getTuoi()<<"|"<<kh.getGioitinh()<<"|"<<kh.getMK()<<"|"<<kh.getPhone()<<"|";
        out<<endl;
        out.close();
        cout << "~-Da ghi khach hang vao file-~\n";
    } else {
        cout << "~-Khong the mo file khachhang.txt de ghi-~\n";
    }
    out.close();
}

void ghifileNHANVIEN(NhanVien &nv){
    ifstream in;
    ofstream out;
    out.open("nhanvien.txt", ios::app);
    if(out.is_open()){
    out<<nv.getuID() <<"|"<<nv.getTen()<<"|"<<nv.getTuoi()<<"|"<<nv.getGioitinh()<<"|"<<nv.getMK()<<"|"<<nv.getPhone()<<"|";
        out<<endl;
        out.close();
        cout << "~-Da ghi nhan vieng vao file-~\n";
    } else {
        cout << "~-Khong the mo file nhanvien.txt de ghi-~\n";
    }
    out.close();
}

void ghifileQUANLY(QuanLy &ql){
    ifstream in;
    ofstream out;
    out.open("quanly.txt", ios::app);
    if(out.is_open()){
        out<<ql.getuID() <<"|"<<ql.getTen()<<"|"<<ql.getTuoi()<<"|"<<ql.getGioitinh()<<"|"<<ql.getMK()<<"|"<<ql.getPhone()<<"|";
        out<<endl;
        out.close();
        cout << "~-Da ghi quan ly vao file-~\n";
    } else {
        cout << "~-Khong the mo file quanly.txt de ghi-~\n";
    }
    out.close();
}

long long dangky(vector<KhachHang> &kh, vector<NhanVien> &nv, vector<QuanLy> &ql){
    cout<<"---------------------------------------DANG KI---------------------------------------"<<endl;
    cout<<"Ban muon dang ky tai khoan :\n";
    cout<<"1. Khach hang\n";
    cout<<"2. Nhan vien\n";
    cout<<"3. Quan ly\n";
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
        getline(cin,mk); kh_temp.changeMK(mk);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
        ghifileKHACHHANG(kh_temp);
        kh.push_back(kh_temp);
        return kh_temp.getuID();
    }
    if(k==2){
        NhanVien nv_temp;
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
        getline(cin,mk); nv_temp.changeMK(mk);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
        ghifileNHANVIEN(nv_temp);
        nv.push_back(nv_temp);
        return nv_temp.getuID();
    }
    if(k==3){
        QuanLy ql_temp;
        if(ql.size() == 1) {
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
        getline(cin,mk); ql_temp.changeMK(mk);
        cout<<"-------------------Ban dang ki tai khoan khach hang thanh cong-------------------\n";
        ghifileQUANLY(ql_temp);
        ql.push_back(ql_temp);
        return ql_temp.getuID();
    } while(true);
}

void docfileKH(vector<KhachHang> &kh){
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
        cout<<"Da doc file khach hang thanh cong!\n";
        in.close();
    } else cout<<"Khong the mo file khach hang.\n";
}

void docfileNV(vector<NhanVien> &nv){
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
        cout<<"Da doc file nhan vien thanh cong!\n";
        in.close();
    } else cout<<"Khong the mo file nhan vien.\n";
}

void docfileQL(vector<QuanLy> &ql){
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
        cout<<"Da doc file quan ly thanh cong!\n";
        in.close();
    } else cout<<"Khong the mo file quan ly.\n";
}

void firstdisplay(){
    cout<<"                                      +--------------MENU--------------+"<<endl;
	cout<<"                                      |         1. Dang nhap           |"<<endl;
	cout<<"                                      |         2. Dang ky             |"<<endl;
    cout<<"                                      |         3. Thoat phan mem      |"<<endl;
	cout<<"                                      +--------------------------------+"<<endl;
}

int main(){
    vector<KhachHang> kh; docfileKH(kh);
    vector<NhanVien> nv;
    vector<QuanLy> ql;
    firstdisplay();
    int k;
    do{
            cout<<"                                     -NHAP LUA CHON CUA BAN (1 HOAC 2 HOAC 3): ";
            cin>>k;
    }while(k!=1 && k!=2 && k!=3);
    if(k==1){
        dangnhap(kh,nv,ql);
    }
    if(k==2){
        dangky(kh, nv, ql);
    }
    if(k==3){
        return 0;
    }
    return 0;
}