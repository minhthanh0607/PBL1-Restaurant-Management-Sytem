#include<iostream>
#include<math.h>
#include<fstream>
#include<string>
#include<sstream>
#include<iomanip>
#include<vector>
#include<conio.h>
#include<windows.h>
using namespace std;
class user
{
    private:
        string mk;
    public:
        int namsinh;
        string getpw()
        {
            return mk;
        }
        void changepw(string s)
        {
            mk=s;
        }
        long long uID;
        string user_name,gioitinh;
        virtual void doimatkhau()
        {
            cout<<"Khong the doi mat khau vi khong ro dinh dang doi tuong dang thao tac!!!"<<endl;
        }
        virtual void hienthithongtincanhan()
        {
            cout<<left<<setw(30)<<"0.ID cua nguoi dung:"<<uID<<endl;
            cout<<left<<setw(30)<<"1.Ho va ten nguoi dung:"<<user_name<<endl;
            cout<<left<<setw(30)<<"2.Nam sinh:"<<namsinh<<endl;
            cout<<left<<setw(30)<<"3.Gioi tinh:"<<gioitinh<<endl;
        }
};
class giaovien: public user
{  
    public: 
        int sokhoahoc;
        friend ostream& operator<<(ostream&, giaovien& gv);
        vector<int> khoahocdatao;
        giaovien& operator = (giaovien& gv1)
        {
            changepw(gv1.getpw());namsinh=gv1.namsinh;uID=gv1.uID;
            user_name=gv1.user_name;gioitinh=gv1.gioitinh;
            sokhoahoc=gv1.sokhoahoc;
            khoahocdatao=gv1.khoahocdatao;
            return *this;
        }
        void hienthithongtincanhan()
        {
            cout<<left<<setw(30)<<"0.ID cua giao vien:"<<uID<<endl;
            cout<<left<<setw(30)<<"1.Ho va ten giao vien:"<<user_name<<endl;
            cout<<left<<setw(30)<<"2.Nam sinh:"<<namsinh<<endl;
            cout<<left<<setw(30)<<"3.Gioi tinh:"<<gioitinh<<endl;
        }
        void doimatkhau()
        { 
            cout<<"+-------------------------------------DOI MAT KHAU-------------------------------------+"<<endl;
            string mk;
            cout<<"Nhap mat khau cu cua ban:"; cin.ignore();getline(cin,mk);
            while(mk != this->getpw())
            {
                cout<<"Mat khau nhap khong chinh xac . vui long nhap lai: "; getline(cin,mk);
            }
            
            string mkmoi; cout<<"Nhap mat khau moi:"; getline(cin,mkmoi);
            string mk_nhap; cout<<"Xac nhan lai mau khau moi:"; getline(cin,mk_nhap);
            if(mk_nhap==mkmoi)
            {
                this->changepw(mkmoi);
            }    
            else 
            { 
                while(mk_nhap != mkmoi)
                {
                    cout<<"Mat khau xac nhan khong dung . Vui long nhap lai!!!"<<endl;
                    cout<<"Nhap mat khau moi:"; getline(cin,mkmoi);
                    cout<<"Xac nhan lai mau khau moi:"; getline(cin,mk_nhap);
                }
                this->changepw(mkmoi);
            }
            cout<<"\n-----------------------------------DOI MAT KHAU THANH CONG-----------------------------------"<<endl;  
        }
};
class khoahoc: public giaovien
{
    public:
        int cID,sl_hs;
        string course_name,thoigianhoc,tiendo,linkkhoahoc,baitap;
        friend ostream& operator << (ostream& os,khoahoc& kh)
        {
            os<<left<<setw(3)<<kh.cID<<" | "<<left<<setw(25)<<kh.course_name<<" | "<<left<<setw(5)<<kh.uID<<" | "<<left<<setw(25)<<kh.user_name<<" | "
              <<left<<setw(8)<<kh.tiendo<<" | "<<left<<setw(15)<<kh.thoigianhoc<<" | "<<left<<setw(5)<<kh.sl_hs<<" | "<<left<<setw(35)<<kh.linkkhoahoc<<" | "<<kh.baitap<<endl;
            return os;
        }
        khoahoc& operator = (khoahoc& kh1)
        {
            cID=kh1.cID;sl_hs=kh1.sl_hs; course_name=kh1.course_name;thoigianhoc=kh1.thoigianhoc;tiendo=kh1.tiendo;
            linkkhoahoc=kh1.linkkhoahoc; baitap=kh1.baitap; uID=kh1.uID;user_name=kh1.user_name;changepw(kh1.getpw());sokhoahoc=kh1.sokhoahoc;
            namsinh=kh1.namsinh;gioitinh=kh1.gioitinh;khoahocdatao=kh1.khoahocdatao;
            return *this;
        }
};
class hocsinh: public user
{   
    public:
        vector<int> cID_thamgia;
        int sl_khoahocthamgia;
        friend ostream& operator<<(ostream&, hocsinh& hs );
        hocsinh& operator = (hocsinh& hs1)
        {
            changepw(hs1.getpw());namsinh=hs1.namsinh;uID=hs1.uID;
            user_name=hs1.user_name;gioitinh=hs1.gioitinh;
            cID_thamgia=hs1.cID_thamgia;
            sl_khoahocthamgia=hs1.sl_khoahocthamgia;
            return *this;
        }
        void hienthithongtincanhan()
        {
            cout<<left<<setw(30)<<"0.ID cua hoc sinh:"<<uID<<endl;
            cout<<left<<setw(30)<<"1.Ho va ten hoc sinh:"<<user_name<<endl;
            cout<<left<<setw(30)<<"2.Nam sinh:"<<namsinh<<endl;
            cout<<left<<setw(30)<<"3.Gioi tinh:"<<gioitinh<<endl;
        }
        void doimatkhau()
        {
            string matkhaucu;
            cout << "----------------------------------DOI MAT KHAU----------------------------------\n";
            cout << "Nhap mat khau cu cua ban: ";
            cin.ignore(); getline(cin, matkhaucu);
            while(matkhaucu != this->getpw())
            {
                cout<<"Mat khau cu khong dung;hay nhap lai:"; getline(cin, matkhaucu);
            }
            string matkhaumoi;
            cout << "Nhap mat khau moi: ";
            getline(cin, matkhaumoi);
            string mk_nhap;
            cout<<"Xac nhan lai mat khau moi:";getline(cin, mk_nhap);
            if(mk_nhap==matkhaumoi)
            {
                this->changepw(matkhaumoi);
            }
            else
            {
                while(mk_nhap!=matkhaumoi)
                {
                cout<<"Mat khau khong giong voi mat khau moi. Vui long nhap lai!!! "<<endl; 
                cout << "Nhap mat khau moi: ";getline(cin, matkhaumoi);
                cout<<"Xac nhan lai mat khau moi:";getline(cin, mk_nhap);
                }
                this->changepw(matkhaumoi);
            }
            cout << "\n-------------------------DOI MAT KHAU THANH CONG-------------------------\n";
        }
};
ostream& operator<<(ostream& out, giaovien& gv)
{
    out<<left<<setw(5)<<gv.uID<<" | "<<left<<setw(25)<<gv.user_name<<" | "<<left<<setw(4)<<gv.namsinh<<" | "<<left<<setw(3)<<gv.gioitinh<<" | "<<left<<setw(1)<<gv.sokhoahoc<<endl;
    return out;
}
ostream& operator<<(ostream& out, hocsinh& hs)
{
    out<<left<<setw(5)<<hs.uID<<" | "<<left<<setw(25)<<hs.user_name<<" | "<<left<<setw(4)<<hs.namsinh<<" | ";
    for(int i=0;i<hs.cID_thamgia.size();i++)
        {
            out<<hs.cID_thamgia[i]<<" ";
        }
    return out;
}
void docfilekhoahoc(vector<khoahoc> &kh)    //đọc file khóa học
{
    fstream mf;int n;
    mf.open("khoahoc.txt",ios::in);
    string tmp,line;
    if(mf.is_open())
    {
        cout<<"Da doc file khoa hoc thanh cong!!!"<<endl;
        while(getline(mf,line))
        {
            stringstream ss(line);n=0;
            khoahoc kh_tmp;
            while(ss>>tmp)
            {
                if(tmp=="|")
                    n++;
                else
                {
                    switch(n)
                    {
                        case 0: kh_tmp.cID=stoi(tmp);break;
                        case 1: kh_tmp.course_name=kh_tmp.course_name+tmp+" ";break;
                        case 2: kh_tmp.uID=stoll(tmp);break;
                        case 3: kh_tmp.user_name=kh_tmp.user_name+tmp+" "; break;
                        case 4: kh_tmp.tiendo=tmp;break;
                        case 5: kh_tmp.thoigianhoc=tmp;break;
                        case 6: kh_tmp.sl_hs=stoi(tmp);break;
                        case 7: kh_tmp.linkkhoahoc=tmp;break;
                        case 8: kh_tmp.baitap=tmp;break;
                    }
                }
            }
            kh.push_back(kh_tmp);
        }
    }
    else
        cout<<"Da doc file khoa hoc that bai"<<endl;
    mf.close();
}

void danhsachkhoahoc_trenhethong(vector<khoahoc> kh)    //xuất danh sách tổng khóa học chi tiết
{
    cout<<"----------------Day la danh sach cac khoa hoc hien co tren he thong:----------------"<<endl;
    cout<<left<<setw(15)<<"ID khoa hoc"<<"\t"<<left<<setw(30)<<"Ten khoa hoc"<<"\t"<<left<<setw(10)<<"ID giao vien"<<"\t"<<left<<setw(25)<<"Ten giao vien"<<"\t"
        <<left<<setw(7)<<"Tien do"<<"\t"<<left<<setw(20)<<"Thoi gian hoc"<<"\t"<<left<<setw(5)<<"SL-HS"<<endl;; 
    for(int i=0;i<kh.size();i++)
    {
        cout<<left<<setw(15)<<kh[i].cID<<"\t"<<left<<setw(30)<<kh[i].course_name<<"\t"<<left<<setw(10)<<kh[i].uID<<"\t"<<left<<setw(25)<<kh[i].user_name<<"\t"
            <<left<<setw(7)<<kh[i].tiendo<<"\t"<<left<<setw(20)<<kh[i].thoigianhoc<<"\t"<<left<<setw(5)<<kh[i].sl_hs<<endl;
    }
}

void docfilegiaovien(vector<giaovien> &gv)  //đọc file giáo viên
{
    fstream mf;int n;
    mf.open("giaovien.txt",ios::in);
    string tmp,line;
    if(mf.is_open())
    {
        cout<<"Da doc file giao vien thanh cong!!!"<<endl;
        while(getline(mf,line))
        {
            stringstream ss(line);n=0;
            giaovien gv_tmp;
            while(ss>>tmp)
            {
                if(tmp=="|")
                    n++;
                else
                {
                    switch(n)
                    {
                        case 0: gv_tmp.uID=stoll(tmp);break;
                        case 1: gv_tmp.user_name=gv_tmp.user_name+tmp+" ";break;
                        case 2: gv_tmp.namsinh=stoi(tmp);break;
                        case 3: gv_tmp.changepw(tmp); break;
                        case 4: gv_tmp.gioitinh=tmp;break;
                        case 5: gv_tmp.sokhoahoc=stoi(tmp);break;
                        case 6: gv_tmp.khoahocdatao.push_back(stoi(tmp));break;
                    }
                }
            }
            gv.push_back(gv_tmp);
        }
    }
    else
        cout<<"Da doc file giao vien that bai"<<endl;
    mf.close();
}

void docfilehocsinh(vector<hocsinh> &hs)    //đọc file học sinh
{
    fstream mf;int n;
    mf.open("hocsinh.txt",ios::in);
    string tmp,line;
    if(mf.is_open())
    {
        cout<<"Da doc file hoc sinh thanh cong!!!"<<endl;
        while(getline(mf,line))
        {
            stringstream ss(line);n=0;
            hocsinh hs_tmp;
            while(ss>>tmp)
            {
                if(tmp=="|")
                    n++;
                else
                {
                    switch(n)
                    {
                        case 0: hs_tmp.uID=stoll(tmp);break;
                        case 1: hs_tmp.user_name=hs_tmp.user_name+tmp+" ";break;
                        case 2: hs_tmp.namsinh=stoi(tmp);break;
                        case 3: hs_tmp.gioitinh=tmp;break;
                        case 4: hs_tmp.changepw(tmp); break;
                        case 5: hs_tmp.sl_khoahocthamgia=stoi(tmp);break;
                        case 6: hs_tmp.cID_thamgia.push_back(stoi(tmp));break;
                    }
                }
            }
            hs.push_back(hs_tmp);
        }        
    }
    else
        cout<<"Da doc file hoc sinh that bai"<<endl;
    mf.close();
}

void hienthimenudangnhap(){ //hiển thị menu đăng nhập
    cout<<"+---------------------------------------------------WELCOME---------------------------------------------------+"<<endl;
    cout<<"|                                                                                                             |"<<endl;
    cout<<"|                                       -HE THONG QUAN LI HOC TRUC TUYEN-                                     |"<<endl;
    cout<<"|                                                                                                             |"<<endl;
    cout<<"|            Thanh vien:                                                                                      |"<<endl;
    cout<<"|            -Chau Quoc Tuan          24VDT                                                                   |"<<endl;
    cout<<"|            -Tran Minh Phong         24VDT                                                                   |"<<endl;
    cout<<"|                                                                                                             |"<<endl;
    cout<<"|            Giang vien huong dan:                                                                            |"<<endl;
    cout<<"|            -Van Phu Tuan            DTVT                                                                    |"<<endl;
    cout<<"|                                                                                                             |"<<endl; 
    cout<<"|            Hoc phan:                                                                                        |"<<endl;
    cout<<"|            -PBL1: Lap trinh         DTVT                                                                    |"<<endl;
    cout<<"|                                                                                                             |"<<endl;  
    cout<<"+-------------------------------------------------------------------------------------------------------------+"<<endl; 
	cout<<"                                      +--------------MENU--------------+"<<endl;
	cout<<"                                      |         1. Dang nhap           |"<<endl;
	cout<<"                                      |         2. Dang ki             |"<<endl;
    cout<<"                                      |         3. Thoat phan mem      |"<<endl;
	cout<<"                                      +--------------------------------+"<<endl;
}

long long dangnhap(vector<hocsinh> hs,vector<giaovien> gv)    //hàm đăng nhập
{
    cout<<"---------------------------------------DANG NHAP---------------------------------------"<<endl;
    long long id;string pw;
    int n=0;
    do
    {
        if(n>=1)    
            cout<<"Ban da nhap sai thong tin!!! Moi ban nhap lai:"<<endl;
        cout<<"Moi ban nhap ID nguoi dung: ";cin>>id;cin.ignore();
        cout<<"Moi ban nhap mat khau: ";getline(cin,pw);
        for(int i=0;i<hs.size();i++)
        {
            if(id==hs[i].uID && pw==hs[i].getpw())
            {
                cout<<"-----------------Chao mung hoc sinh "<<hs[i].user_name<<" quay lai!-----------------"<<endl;return id;
            }
            else if(id==hs[i].uID && pw!=hs[i].getpw())
            {
                while(pw!=hs[i].getpw())
                {
                    cout<<"Ban da nhap sai mat khau!!! Moi ban nhap lai:"<<endl;
                    cout<<"Moi ban nhap lai mat khau: ";cin>>pw;
                }
                cout<<"-----------------Chao mung hoc sinh "<<hs[i].user_name<<" quay lai!-----------------"<<endl;return id;
            }
        }
        for(int i=0;i<gv.size();i++)
        {
            if(id==gv[i].uID && pw==gv[i].getpw())
            {
                cout<<"-----------------Chao mung giao vien "<<gv[i].user_name<<" quay lai!-----------------"<<endl;return id;
            }
            else if(id==gv[i].uID && pw!=gv[i].getpw())
            {
                while(pw!=gv[i].getpw())
                {
                    cout<<"Ban da nhap sai mat khau!!! Moi ban nhap lai:"<<endl;
                    cout<<"Moi ban nhap lai mat khau: ";cin>>pw;
                }
                cout<<"-----------------Chao mung giao vien "<<gv[i].user_name<<" quay lai!-----------------"<<endl;return id;
            }
        }
        n++;
    }while(n>=1);
    return 0;
}

void ghiHSvaofile(hocsinh &hs){ //Hàm ghi thêm thông tin 1 học sinh vào file:
    ofstream file("hocsinh.txt", ios::app); // mở file ở chế độ ghi nối tiếp
    if (file.is_open()) 
    {
        file<<left<<setw(5)<<hs.uID <<" | "<<left<<setw(25)<<hs.user_name<<" | "<<left<<setw(4)<<hs.namsinh<<" | "
            <<left<<setw(3)<<hs.gioitinh<<" | "<<left<<setw(15)<<hs.getpw()<<" | "<<left<<setw(1)<<hs.sl_khoahocthamgia<<" | ";
        for(int i=0;i<hs.cID_thamgia.size();i++)
        {
            file<<hs.cID_thamgia[i]<<" ";
        }
        file<<endl;
        file.close();
        cout << "~-Da ghi hoc sinh vao file-~\n";
    } else {
        cout << "~-Khong the mo file hocsinh.txt de ghi-~\n";
    }
}

void ghiGVvaofile(giaovien &gv){ //Hàm ghi thêm thông tin 1 giáo viên vào file:
    ofstream file("giaovien.txt", ios::app); // mở file ở chế độ ghi nối tiếp
    if (file.is_open()) 
    {
        file<<left<<setw(5)<<gv.uID<<" | "<<left<<setw(25)<<gv.user_name<<" | "<<left<<setw(4)<<gv.namsinh<<" | "<<left<<setw(14)<<gv.getpw()<<" | "
            <<left<<setw(3)<<gv.gioitinh<<" | "<<left<<setw(1)<<gv.sokhoahoc<<" | ";
        for(int i=0;i<gv.khoahocdatao.size();i++)
        {
            file<<gv.khoahocdatao[i]<<" ";
        }
        file<<endl;
        file.close();
        cout << "~-Da ghi giao vien vao file-~\n";
    } else {
        cout << "~-Khong the mo file giaovien.txt de ghi-~\n";
    }
}

long long dangky(vector<hocsinh> &hs,vector<giaovien> &gv)   //hàm đăng kí
{
    cout<<"---------------------------------------DANG KI---------------------------------------"<<endl;
    cout<<"Ban muon dang ki tai khoan :\n";
    cout<<"1. Hoc sinh\n";
    cout<<"2. Giao vien\n";int a;string mk;
    do
    {
        cout<<"Vui long chon 1 hoac 2:";
        cin>>a; 
    }while(a!=1 && a!=2);
    if(a==1)
    {
        hocsinh hs_tmp;hs_tmp.uID=hs[hs.size()-1].uID+1;
        cout<<"0.ID dang nhap cua ban la:"<<hs_tmp.uID<<endl;
        cin.ignore();
        cout<<"1.Nhap ten nguoi dung: ";getline(cin,hs_tmp.user_name);
        cout<<"2.Nhap nam sinh: ";cin>>hs_tmp.namsinh;cin.ignore();
        cout<<"3.Nhap gioi tinh(Nam/Nu): ";getline(cin,hs_tmp.gioitinh);
        cout<<"4.Nhap mat khau: ";getline(cin,mk);hs_tmp.changepw(mk);
        cout<<"-------------------Ban dang ki tai khoan hoc sinh thanh cong-------------------\n"; 
        hs_tmp.sl_khoahocthamgia=0;ghiHSvaofile(hs_tmp);
        hs.push_back(hs_tmp);return hs_tmp.uID;
    }
    if(a==2)
    {
        giaovien gv_tmp; gv_tmp.uID=gv[gv.size()-1].uID+1;
        cout<<"0.ID dang nhap cua ban la:"<<gv_tmp.uID<<endl;cin.ignore();
        cout<<"1.Nhap ten nguoi dung: ";getline(cin,gv_tmp.user_name);
        cout<<"2.Nhap nam sinh: ";cin>>gv_tmp.namsinh;cin.ignore();
        cout<<"3.Nhap gioi tinh: ";getline(cin, gv_tmp.gioitinh);
        cout<<"4.Nhap mat khau :"; getline(cin,mk);gv_tmp.changepw(mk);
        cout<<"-------------------Ban dang ki tai khoan giao vien thanh cong-------------------\n";
        gv_tmp.sokhoahoc=0;ghiGVvaofile(gv_tmp);
        gv.push_back(gv_tmp); return gv_tmp.uID;
    }
    return 0;
}

void chucnangHS(hocsinh &hs)    //Hàm xuất ra menu chức năng học sinh
{
    getch();
    system("cls");
    cout<<hs.uID<<"-"<<hs.user_name<<endl;
    cout<<"                              +---------------------------------CHUC NANG HOC SINH---------------------------------+"<<endl;
    cout<<"                              |                               1.Danh sach khoa hoc dang tham gia                   |"<<endl;
    cout<<"                              |                               2.Danh sach khoa hoc tren he thong                   |"<<endl;
    cout<<"                              |                               3.Nhan link tham gia buoi hoc                        |"<<endl;
    cout<<"                              |                               4.Nhan link bai tap                                  |"<<endl;
    cout<<"                              |                               5.Chinh sua thong tin                                |"<<endl;
    cout<<"                              |                               6.Dang ki khoa hoc                                   |"<<endl;
    cout<<"                              |                               7.Doi mat khau                                       |"<<endl;
    cout<<"                              |                               8.Dang xuat                                          |"<<endl;
    cout<<"                              +------------------------------------------------------------------------------------+"<<endl;
}

void chucnangGV(giaovien &gv)   //Hàm xuất ra menu chức năng giáo viên
{
    getch();
    system("cls");
    cout<<gv.uID<<"-"<<gv.user_name<<endl;
    cout<<"                              +---------------------------------CHUC NANG GIAO VIEN---------------------------------+"<<endl;
    cout<<"                              |                               1.Tao khoa hoc                                        |"<<endl;
    cout<<"                              |                               2.Xoa khoa hoc                                        |"<<endl;
    cout<<"                              |                               3.Danh sach khoa hoc (Da tao/Tren he thong)           |"<<endl;
    cout<<"                              |                               4.Chinh sua khoa hoc                                  |"<<endl;
    cout<<"                              |                               5.Tai len link bai tap moi                            |"<<endl;
    cout<<"                              |                               6.Chinh sua thong tin                                 |"<<endl;
    cout<<"                              |                               7.Doi mat khau                                        |"<<endl;
    cout<<"                              |                               8.Dang xuat                                           |"<<endl;
    cout<<"                              +-------------------------------------------------------------------------------------+"<<endl;
}

void danhsachkhoahoc_dangthamgia(hocsinh hs,vector<khoahoc> kh) //Hàm xuất ra danh sách các khóa học mà học sinh đang tham gia
{   
    if(hs.cID_thamgia.size()==0)
    {
        cout<<"--------Ban chua dang ki khoa hoc nao ca !--------";return ;
    }
    cout<<"-----------------Danh sach khoa hoc ban dang tham gia la:-----------------"<<endl;
    cout<<left<<setw(3)<<"ID"<<" | "<<left<<setw(25)<<"Ten khoa hoc"<<" | "<<left<<setw(5)<<"ID KH"<<" | "<<left<<setw(25)<<"Ten nguoi dung"<<" | "
              <<left<<setw(8)<<"Tien do"<<" | "<<left<<setw(15)<<"Thoi gian hoc"<<" | "<<left<<setw(5)<<"SL HS"<<" | "<<left<<setw(35)<<"Link khoa hoc"<<" | "<<"Link bai tap"<<endl;
    for(int i=0;i<hs.cID_thamgia.size();i++)
    {
        for(int j=0;j<kh.size();j++)
        {
            if(hs.cID_thamgia[i]==kh[j].cID)
                cout<<kh[j];
        }
    }
    return ;
}

void nhanlinkKH(hocsinh &hs,vector<khoahoc> kh)     //Hàm chức năng xuất ra link bài tập của khóa học
{
    cout<<"--------Day la link tham gia buoi hoc trong cac khoa hoc ma ban tham gia--------"<<endl;
    for(int i=0;i<hs.cID_thamgia.size();i++)
    {
        for(int j=0;j<kh.size();j++ )
        {
           if(hs.cID_thamgia[i]==kh[j].cID) 
            {
                cout<<left<<setw(3)<<kh[j].cID<<" | "<<left<<setw(30)<<kh[j].course_name<<" | "<<kh[j].linkkhoahoc<<endl;
            }
        }
    }
}

void nhanlinkBT(hocsinh &hs,vector<khoahoc> kh) //Hàm chức năng xuất ra link khóa học của khóa học
{
    cout<<"--------Day la link cac bai tap cua khoa hoc ma ban tham gia:--------"<<endl;
    for(int i=0;i<hs.cID_thamgia.size();i++)
    {
        for(int j=0;j<kh.size();j++ )
        {
           if(hs.cID_thamgia[i]==kh[j].cID) 
            {
                cout<<left<<setw(3)<<kh[j].cID<<" | "<<left<<setw(30)<<kh[j].course_name<<" | "<<kh[j].baitap<<endl;
            }
        }
    }
}

void suaGVtrongfile(vector<giaovien> &gv)   //Hàm ghi thông tin giáo viên vào trong file
{
    ofstream file;
    file.open("giaovien.txt",ios::out);
    if(file.is_open())
    {
        for(int i=0;i<gv.size();i++)
        {
            file<<left<<setw(5)<<gv[i].uID<<" | "<<left<<setw(25)<<gv[i].user_name<<" | "<<left<<setw(4)<<gv[i].namsinh<<" | "
            <<left<<setw(14)<<gv[i].getpw()<<" | "<<left<<setw(3)<<gv[i].gioitinh<<" | "<<left<<setw(2)<<gv[i].sokhoahoc<<" | ";
            for(int j=0;j<gv[i].khoahocdatao.size();j++)
            {
                file<<gv[i].khoahocdatao[j]<<" ";
            }
            file<<endl;
        }
    }
    file.close();
}

void suaHStrongfile(vector<hocsinh> &hs)    //Hàm ghi thông tin học sinh vào trong file
{
    ofstream file;
    file.open("hocsinh.txt",ios::out);
    if(file.is_open())
    {
        for(int i=0;i<hs.size();i++)
        {
            file<<left<<setw(5)<<hs[i].uID <<" | "<<left<<setw(25)<<hs[i].user_name<<" | "<<left<<setw(4)<<hs[i].namsinh<<" | "
                <<left<<setw(3)<<hs[i].gioitinh<<" | "<<left<<setw(15)<<hs[i].getpw()<<" | "<<left<<setw(1)<<hs[i].sl_khoahocthamgia<<" | ";
            for(int j=0;j<hs[i].cID_thamgia.size();j++)
            {
                file<<hs[i].cID_thamgia[j]<<" ";
            }
            file<<endl;
        }
    }
    file.close();
}

void suaKHtrongfile(vector<khoahoc> &kh){   //Hàm ghi thông tin học sinh vào trong file:
    ofstream file;
    file.open("khoahoc.txt",ios::out);
    if(file.is_open())
    {
        for(int i=0;i<kh.size();i++)
        {
            file<<left<<setw(3)<<kh[i].cID<<" | "<<left<<setw(25)<<kh[i].course_name<<" | "<<left<<setw(5)<<kh[i].uID<<" | "
            <<left<<setw(25)<<kh[i].user_name<<" | "<<left<<setw(3)<<kh[i].tiendo<<" | "<<left<<setw(15)<<kh[i].thoigianhoc<<" | "
            <<left<<setw(2)<<kh[i].sl_hs<<" | "<<left<<setw(35)<<kh[i].linkkhoahoc<<" | "<<kh[i].baitap<<" ";
            file<<endl;
        }
    }
    file.close();
}

void chinhsuathongtinGV(vector<giaovien> &gv,giaovien &gv1) //Hàm chức năng chỉnh sửa thông tin giáo viên:
{ 
    int n;user *login_user;
    for(int i=0;i<gv.size();i++)
    {
        if(gv1.uID==gv[i].uID)
        {
            login_user=&gv1;
            login_user->hienthithongtincanhan();
            cout<<"                              +----------------------------CHUC NANG CHINH SUA THONG TIN----------------------------+"<<endl;
            cout<<"                              |                               1.Chinh sua ho va ten                                 |"<<endl;
            cout<<"                              |                               2.Chinh sua nam sinh                                  |"<<endl;
            cout<<"                              |                               3.Chinh sua gioi tinh                                 |"<<endl;               
            cout<<"                              |                               4.Thoat chinh sua                                     |"<<endl;
            cout<<"                              +-------------------------------------------------------------------------------------+"<<endl;   
            while(1==1)
            {
                cout<<"                                                \n Nhap lua chon cua ban: ";cin>>n;   
                switch(n)
                {
                        case 1: cout<<"\n-Day la ho va ten cu cua ban: "<<gv1.user_name<<endl;
                                cout<<"-Moi ban nhap ten moi: "; cin.ignore(); getline(cin,gv1.user_name);
                                cout<<"-------Da chinh sua thong tin-------";break;
                        case 2: cout<<"\n-Day la nam sinh cu cua ban: "<<gv1.namsinh<<endl;
                                cout<<"-Moi ban nhap nam sinh moi: "; cin>>gv1.namsinh;
                                cout<<"-------Da chinh sua thong tin-------";break;
                        case 3: cout<<"-\nDay la gioi tinh cu cua ban: "<<gv1.gioitinh<<endl;
                                cout<<"-Moi ban nhap gioi tinh moi: "; cin.ignore(); getline(cin,gv1.gioitinh);
                                cout<<"-------Da chinh sua thong tin-------";break;
                        case 4:gv[i]=gv1;cout<<"                     -------------BAN DA SUA THONG TIN THANH CONG-------------"<<endl; suaGVtrongfile(gv);return;break;
                    default:gv[i]=gv1;cout<<"                     -------------BAN DA SUA THONG TIN THANH CONG-------------"<<endl; suaGVtrongfile(gv);return;break;
                }  
            } 
        }
    }
}

void chinhsuathongtinHS(vector<hocsinh> &hs,hocsinh &hs1)   //Hàm chức năng chỉnh sửa thông tin học sinh
{ 
    int n;user *login_user;
    for(int i=0;i<hs.size();i++)
    {
        if(hs1.uID==hs[i].uID)
        {
            login_user=&hs1;
            login_user->hienthithongtincanhan();
            cout<<"                              +----------------------------CHUC NANG CHINH SUA THONG TIN----------------------------+"<<endl;
            cout<<"                              |                               1.Chinh sua ho va ten                                 |"<<endl;
            cout<<"                              |                               2.Chinh sua nam sinh                                  |"<<endl;
            cout<<"                              |                               3.Chinh sua gioi tinh                                 |"<<endl;               
            cout<<"                              |                               4.Thoat chinh sua                                     |"<<endl;
            cout<<"                              +-------------------------------------------------------------------------------------+"<<endl;
            while(1==1) 
            {
                cout<<"\n                                                  MOI BAN DUA RA LUA CHON CHINH SUA: ";cin>>n;
                switch (n)
                {
                    case 1: cout<<"\n-Day la ho va ten cu cua ban: "<<login_user->user_name<<endl;
                            cout<<"-Moi ban nhap ten moi:"; cin.ignore(); getline(cin,hs1.user_name);hs[i]=hs1;
                            cout<<"-------Da chinh sua thong tin-------";break;
                    case 2: cout<<"\n-Day la nam sinh cu cua ban: "<<login_user->namsinh<<endl;
                            cout<<"-Moi ban nhap nam sinh moi:"; cin>>hs1.namsinh;hs[i]=hs1;
                            cout<<"-------Da chinh sua thong tin-------";break;
                    case 3: cout<<"-\nDay la gioi tinh cu cua ban: "<<login_user->gioitinh<<endl;
                            cout<<"-Moi ban nhap gioi tinh moi:"; cin.ignore(); getline(cin,hs1.gioitinh);hs[i]=hs1;
                            cout<<"-------Da chinh sua thong tin-------";break;
                    case 4:hs[i]=hs1;  cout<<"                                 \n-------Ban da chinh sua thong tin thanh cong-------"<<endl;suaHStrongfile(hs);return;break;
                    default:hs[i]=hs1; cout<<"                                 \n-------Ban da chinh sua thong tin thanh cong-------"<<endl;suaHStrongfile(hs);return;break;
                }   
            }
        } 
    }
}

void danhsachkhoahoc_datao(giaovien login_gv,vector<khoahoc> kh)    //Hàm chức năng xuất ra danh sách các khóa học mà giáo viên đã tạo
{
    cout<<"-----------------Danh sach khoa hoc ban da tao la:-----------------"<<endl;
    cout<<left<<setw(15)<<"ID khoa hoc"<<"\t"<<left<<setw(30)<<"Ten khoa hoc"<<"\t"<<left<<setw(10)<<"ID giao vien"<<"\t"<<left<<setw(25)<<"Ten giao vien"<<"\t"
        <<left<<setw(7)<<"Tien do"<<"\t"<<left<<setw(20)<<"Thoi gian hoc"<<"\t"<<left<<setw(5)<<"SL-HS"<<"\t"<<left<<setw(35)<<"Link khoa hoc"<<"\t"<<"Bai tap"<<endl;
    for(int i=0;i<login_gv.khoahocdatao.size();i++)
    {
        for(int j=0;j<kh.size();j++)
        {
            if(login_gv.khoahocdatao[i]==kh[j].cID)
                cout<<left<<setw(15)<<kh[j].cID<<"\t"<<left<<setw(30)<<kh[j].course_name<<"\t"<<left<<setw(10)<<kh[j].uID<<"\t"<<left<<setw(25)<<kh[j].user_name<<"\t"
                    <<left<<setw(7)<<kh[j].tiendo<<"\t"<<left<<setw(20)<<kh[j].thoigianhoc<<"\t"<<left<<setw(5)<<kh[j].sl_hs<<"\t"<<left<<setw(35)<<kh[j].linkkhoahoc<<"\t"<<kh[j].baitap<<endl;
        }
    }
    return;
}

void xoakhoahoc(vector<khoahoc> &kh,vector<giaovien> &gv, giaovien &login_gv)   //Hàm chức năng xóa khóa học 
{
    bool found=false;
    int idkh,a,b=0;vector<khoahoc> kh_tmp;
    do
    {   system("cls");
        cout<<"----------------Day la danh sach cac khoa hoc ma ban da tao:----------------"<<endl;
        cout<<left<<setw(15)<<"ID khoa hoc"<<"\t"<<left<<setw(30)<<"Ten khoa hoc"<<"\t"<<left<<setw(10)<<"ID giao vien"<<"\t"<<left<<setw(25)<<"Ten giao vien"<<"\t"
            <<left<<setw(7)<<"Tien do"<<"\t"<<left<<setw(20)<<"Thoi gian hoc"<<"\t"<<left<<setw(5)<<"SL-HS"<<endl;
        for(int i=0;i<login_gv.khoahocdatao.size();i++)
        {
            for(int j=0;j<kh.size();j++)
            {
                if(login_gv.khoahocdatao[i]==kh[j].cID)
                {
                    cout<<left<<setw(15)<<kh[j].cID<<"\t"<<left<<setw(30)<<kh[j].course_name<<"\t"<<left<<setw(10)<<kh[j].uID<<"\t"<<left<<setw(25)<<kh[j].user_name<<"\t"
                        <<left<<setw(7)<<kh[j].tiendo<<"\t"<<left<<setw(20)<<kh[j].thoigianhoc<<"\t"<<left<<setw(5)<<kh[j].sl_hs<<endl;break;               
                }
            }
        }
        cout<<"                                     +------------------------------------XOA KHOA HOC------------------------------------+"<<endl;
        cout<<"                                     |                                  1 Xoa khoa hoc                                    |"<<endl;
        cout<<"                                     |                                  2 Thoat xoa khoa hoc                              |"<<endl;
        cout<<"                                     +------------------------------------------------------------------------------------+"<<endl;
        cout<<"                                                 Moi ban dua ra lua chon: ";cin>>a;
        switch(a)
        {
            case 1:
                cout<<"Nhap ID khoa hoc ban muon xoa:";cin>>idkh;
                for(int k=0;k<login_gv.khoahocdatao.size();k++)
                {
                    if(idkh==login_gv.khoahocdatao[k]) 
                    {
                        found=true;
                    }
                }
                if(found==false)
                {
                    cout<<"-----------ID khong nam trong cac khoa hoc cua ban!!-----------"<<endl;
                    cout<<"Nhan ENTER de quay lai xoa khoa hoc..."<<endl;getch();break;
                }
                found=false;
                for(int i=0;i<login_gv.khoahocdatao.size();i++)
                {
                    if(idkh==login_gv.khoahocdatao[i])
                    {
                        login_gv.sokhoahoc--;
                        login_gv.khoahocdatao.erase(login_gv.khoahocdatao.begin()+i);
                        cout<<"----------------Ban da xoa khoa hoc "<<idkh<<" thanh cong----------------"<<endl;found=true;
                        for(int j=0;j<kh.size();j++)
                        {
                            if(idkh==kh[j].cID)
                            {
                                continue;
                            }
                            else
                            {
                                kh_tmp.push_back(kh[j]);
                            }
                        }kh.clear();
                        for(int j=0;j<kh_tmp.size();j++)
                        {
                            kh.push_back(kh_tmp[j]);
                        }
                        suaKHtrongfile(kh);
                    }
                    if(found==true)
                    {
                        for(int j=0;j<gv.size();j++)
                        {
                            if(login_gv.uID==gv[j].uID)
                            {
                                gv[j]=login_gv;suaGVtrongfile(gv);break;
                            }
                        }
                    }
                }
                cout<<"Nhan ENTER de quay lai xoa khoa hoc..."<<endl;getch();break;
            case 2: cout<<"\n----------Ket thuc phien xoa khoa hoc----------\n";b++;break;
            default: cout<<"\n----------Thao tac khong hop le!!!----------\n";
                    cout<<"Nhan ENTER de quay lai man hinh dang ki khoa hoc..."<<endl;getch();break;                
        }
    } while (b==0);return;
}

void dangkikhoahoc(hocsinh &login_hs,vector<hocsinh> &hs,vector<khoahoc> &kh)   //đăng kí khóa học
{   
    int ID,a,b=0,n;
    bool found=false;
    vector<int> dsID;
    do
    {
        system("cls");
        cout<<"----------------Day la danh sach cac khoa hoc hien co ma ban chua dang ki:----------------"<<endl;
        dsID.clear();
        cout<<left<<setw(15)<<"ID khoa hoc"<<"\t"<<left<<setw(30)<<"Ten khoa hoc"<<"\t"<<left<<setw(10)<<"ID giao vien"<<"\t"<<left<<setw(25)<<"Ten giao vien"<<"\t"
            <<left<<setw(7)<<"Tien do"<<"\t"<<left<<setw(20)<<"Thoi gian hoc"<<"\t"<<left<<setw(5)<<"SL-HS"<<endl;; 
        for(int i=0;i<kh.size();i++)
        {
            n=0;
            for(int j=0;j<login_hs.cID_thamgia.size();j++)
            {
                if(kh[i].cID!=login_hs.cID_thamgia[j])
                {
                    n++;
                }
            }
            if(n==login_hs.cID_thamgia.size())
            {
                cout<<left<<setw(15)<<kh[i].cID<<"\t"<<left<<setw(30)<<kh[i].course_name<<"\t"<<left<<setw(10)<<kh[i].uID<<"\t"<<left<<setw(25)<<kh[i].user_name<<"\t"
                    <<left<<setw(7)<<kh[i].tiendo<<"\t"<<left<<setw(20)<<kh[i].thoigianhoc<<"\t"<<left<<setw(5)<<kh[i].sl_hs<<endl;
                dsID.push_back(kh[i].cID);
            }
        }
        cout<<endl;
        cout<<"                              +---------------------------------DANG KI KHOA HOC---------------------------------+"<<endl;
        cout<<"                              |                               1.Dang ki khoa hoc                                 |"<<endl;
        cout<<"                              |                               2.Thoat dang ki khoa hoc                           |"<<endl;
        cout<<"                              +----------------------------------------------------------------------------------+"<<endl;
        cout<<"                                                          \nNhap lua chon cua ban: ";cin>>a;
        switch(a)
        {
            case 1:
                cout<<"Moi ban nhap ID khoa hoc muon dang ki: ";cin>>ID;
                for(int i=0;i<dsID.size();i++)
                {
                    if(ID==dsID[i])
                        found=true;
                }
                if(found==false)
                {
                    cout<<"\n----------ID khoa hoc khong hop le!!!----------\n";
                    cout<<"Nhan ENTER de quay lai man hinh dang ki khoa hoc..."<<endl;getch();break;
                }
                found=false;
                for(int i=0;i<dsID.size();i++)
                {
                    if(ID==dsID[i])
                    {
                        for(int k=0;k<hs.size();k++)
                        {
                            if(login_hs.uID==hs[k].uID)
                            {
                                hs[k].sl_khoahocthamgia+=1;hs[k].cID_thamgia.push_back(ID);login_hs=hs[k];suaHStrongfile(hs);
                                cout<<"\n----------Da dang ki khoa hoc "<<ID<<" thanh cong----------\n";found=true;
                            }  
                        }
                    }
                    if(found==true)
                        break;
                }
                for(int i=0;i<kh.size();i++)
                {
                    if(ID==kh[i].cID)
                    {
                        kh[i].sl_hs+=1;suaKHtrongfile(kh);
                    }
                }
                cout<<"Nhan ENTER de quay lai man hinh dang ki khoa hoc..."<<endl;getch();break;
            case 2: cout<<"\n----------Ket thuc phien dang ki khoa hoc----------\n";b++;break;
            default: cout<<"\n----------Thao tac khong hop le!!!----------\n";
                    cout<<"Nhan ENTER de quay lai man hinh dang ki khoa hoc..."<<endl;getch();break;
        } 
    } while (b==0);
    return;
}

void taokhoahoc(vector<khoahoc> &kh,vector<giaovien> &gv,giaovien &login_gv)    //tạo khóa học
{
    khoahoc kh_tmp;kh_tmp.cID=kh[kh.size()-1].cID+1;
    cout<<"0. ID khoa hoc nay la: "<<kh_tmp.cID<<endl;
    cout<<"1. Ten khoa hoc la: ";cin.ignore();getline(cin,kh_tmp.course_name);
    cout<<"2. ID giao vien phu trach la: "<<login_gv.uID<<endl;kh_tmp.uID=login_gv.uID;
    cout<<"3. Ten giao vien phu trach la: "<<login_gv.user_name<<endl;kh_tmp.user_name=login_gv.user_name;
    cout<<"4. Tien do la: 0%"<<endl;kh_tmp.tiendo="0%";
    cout<<"5. Thoi gian la(Vi du: T2/T4-5h30): ";getline(cin,kh_tmp.thoigianhoc);
    cout<<"6. So luong hoc sinh: 0"<<endl;kh_tmp.sl_hs=0;
    cout<<"7. Link tham gia khoa hoc la: ";getline(cin,kh_tmp.linkkhoahoc);
    cout<<"8. Link bai tap la :";getline(cin,kh_tmp.baitap);
    cout<<"-------Da tao khoa hoc thanh cong-------"<<endl;
    kh.push_back(kh_tmp);suaKHtrongfile(kh);login_gv.sokhoahoc++;login_gv.khoahocdatao.push_back(kh_tmp.cID);
    for(int i=0;i<gv.size();i++)
    {
        if(login_gv.uID==gv[i].uID)
        {
            gv[i]=login_gv;suaGVtrongfile(gv);
        }
    }
    return;
}

void chinhsuakhoahoc(vector<khoahoc> &kh,giaovien &gv)  //chỉnh sửa thông tin khóa học
{

    cout<<"DAY LA CAC KHOA HOC CUA BAN DA TAO:"<<endl;
    danhsachkhoahoc_datao(gv,kh);
    cout<<endl; int id_nhap;
    bool found=false;string nameKH,timeKH,linkKH;
    while(!found)
    {
        cout<<"Nhap ID khoa hoc ban muon chinh sua:"; cin>>id_nhap;
        for(int i=0;i<gv.khoahocdatao.size();i++)
        {
            if(id_nhap==gv.khoahocdatao[i])
            {
                found=true;
                for(int j=0;j<kh.size();j++)
                {
                    if(kh[j].cID==id_nhap)
                    {
                        while(found)
                        {
                            system("cls");
                            cout<<"+-----------------------------------------CHINH SUA KHOA HOC-----------------------------------------+"<<endl;
                            cout<<"|                                         1 Ten khoa hoc                                             |"<<endl;
                            cout<<"|                                         2 Thoi gian hoc                                            |"<<endl;
                            cout<<"|                                         3 Link khoa hoc                                            |"<<endl;
                            cout<<"|                                         4 Thoat chinh sua                                          |"<<endl;
                            cout<<"+----------------------------------------------------------------------------------------------------+"<<endl;
                            int n; cout<<"Moi ban dua ra lua chon:"; cin>>n;
            
                            switch(n)
                            {
                                case 1:{ 
                                        cout<<"Ten khoa hoc cua ban:"<<kh[j].course_name<<endl;cin.ignore();
                                        cout<<"Nhap ten moi:"; cin.ignore(); getline(cin,nameKH);
                                        kh[j].course_name=nameKH; 
                                        cout<<"--------------DA CHINH SUA THONG TIN--------------"<<endl;cout<<"Nhan ENTER de quay lai man hinh chinh sua...";getch(); break;
                                    }
                                case 2:{
                                        cout<<"Thoi gian hoc:"<<kh[j].thoigianhoc<<endl;cin.ignore();
                                        cout<<"Nhap thoi gian hoc moi:"; getline(cin,timeKH);
                                        kh[j].thoigianhoc=timeKH;
                                        cout<<"--------------DA CHINH SUA THONG TIN--------------"<<endl;cout<<"Nhan ENTER de quay lai man hinh chinh sua...";getch(); break;
                                    }
                                case 3:{ 
                                        cout<<"Link khoa hoc :"<<kh[j].linkkhoahoc<<endl;cin.ignore();
                                        cout<<"Dinh kem link moi:"; getline(cin,linkKH);
                                        kh[j].linkkhoahoc=linkKH;
                                        cout<<"--------------DA CHINH SUA THONG TIN--------------"<<endl;cout<<"Nhan ENTER de quay lai man hinh chinh sua...";getch(); break; 
                                    }
                                case 4:{ 
                                    cout<<"--------------DA CHINH SUA THONG TIN--------------"<<endl;return;break;  
                                    }  
                                default:{
                                    cout<<"--------------DA THOAT CHINH SUA THONG TIN--------------"<<endl;return;break;  
                                    }
                            }suaKHtrongfile(kh);
                        }
                    }
                }
            }
        }
        if(!found)
        {
            cout<<"Khong tim thay ID. Vui long nhap lai!!"<<endl;
        }     
    }
   
}

void chinhsualinkBT(vector<khoahoc> &kh, giaovien &gv)  //chỉnh sửa thông tin link bài tập khóa học 
{
    danhsachkhoahoc_datao(gv,kh);
    string linkmoi;int id_nhap;
    bool found=false;
    while(!found)
    {
        cout<<" Nhap ID khoa hoc ban  muon chinh sua link bai tap:"; cin>>id_nhap;
        for(int i=0;i<gv.khoahocdatao.size();i++)
        {
           if(id_nhap==gv.khoahocdatao[i])
           {
                found=true;
                for(int j=0;j<kh.size();j++)
                {
                   if(kh[j].cID==id_nhap)
                   {
                    cout<<"Link bai tap hien tai: "<<kh[j].baitap<<endl;
                    cout<<"Nhap link bai tap moi: ";cin.ignore();getline(cin,kh[j].baitap);
                   }
                }
                suaKHtrongfile(kh);
                cout<<"---------------------Thay doi link bai tap thanh cong---------------------"<<endl;
           }
        }
        if(!found)
        {
            cout<<"ID khoa hoc khong ton tai. Vui long nhap lai!!!"<<endl;
        }
    }
}

int main()
{
    vector<khoahoc> kh;docfilekhoahoc(kh);Sleep(1000);
    vector<giaovien> gv;docfilegiaovien(gv);Sleep(1000);
    vector<hocsinh> hs;docfilehocsinh(hs);Sleep(1000);
    system("cls");
    cout<<"---------------------------------------Da doc file thanh cong---------------------------------------"<<endl;
    int a,n;long long login_id;  
    do
    {              
        hienthimenudangnhap();
        do
        {
            cout<<"                                     -NHAP LUA CHON CUA BAN (1 HOAC 2 HOAC 3): ";
            cin>>a;
        }while(a!=1 && a!=2 && a!=3);
        if(a==1)
        {
            login_id=dangnhap(hs,gv);
        }
        else if(a==2)
        {
            login_id=dangky(hs,gv);
        }
        else if(a==3)
        {
            cout<<"\n                             ----------------------KET THUC-----------------------\n"; 
            system("pause");return 0;
        }
        cout<<"\nNhan ENTER de truy cap man hinh chuc nang...";
        if(login_id>10000 && login_id<20000)
        {
            hocsinh login_hs;
            for(int i=0;i<hs.size();i++)
            {
                if(hs[i].uID==login_id)
                    login_hs=hs[i];
            }
            do
            {
                chucnangHS(login_hs);
                cout<<"                                                         -MOI BAN CHON CHUC NANG: ";cin>>n;
                switch(n)
                {
                    case 1: cout<<endl;danhsachkhoahoc_dangthamgia(login_hs,kh);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;
                    case 2: cout<<endl;danhsachkhoahoc_trenhethong(kh);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;
                    case 3: cout<<endl;nhanlinkKH(login_hs,kh);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;
                    case 4: cout<<endl;nhanlinkBT(login_hs,kh);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;
                    case 5: cout<<endl;chinhsuathongtinHS(hs,login_hs);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;
                    case 6: cout<<endl;dangkikhoahoc(login_hs,hs,kh);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;
                    case 7: 
                    {
                            cout<<endl;user *login_user=new hocsinh;login_user->changepw(login_hs.getpw());login_user->doimatkhau();login_hs.changepw(login_user->getpw());
                            for (int i=0;i<hs.size();i++)
                            {
                                if (hs[i].uID == login_hs.uID)
                                {
                                    hs[i]=login_hs;
                                }
                            }
                            suaHStrongfile(hs);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";delete login_user;break;
                    }
                    case 8: cout<<"                             ------------------Ban da dang xuat thanh cong------------------"<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang..."<<endl;getch();system("cls");break;
                }
            } while (n!=8);
        }
        if(login_id>20000 && login_id<30000)
        {
            giaovien login_gv;
            for(int i=0;i<gv.size();i++)
            {
                if(gv[i].uID==login_id)
                    login_gv=gv[i];
            }
            do
            {
                chucnangGV(login_gv);
                cout<<"                                                         -MOI BAN CHON CHUC NANG: ";cin>>n;
                switch(n)
                {
                    case 1: cout<<endl;taokhoahoc(kh,gv,login_gv);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break;  
                    case 2: cout<<endl;xoakhoahoc(kh,gv,login_gv);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break; 
                    case 3: cout<<endl;danhsachkhoahoc_datao(login_gv,kh);danhsachkhoahoc_trenhethong(kh);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break; 
                    case 4: cout<<endl;chinhsuakhoahoc(kh,login_gv);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break; 
                    case 5: cout<<endl;chinhsualinkBT(kh,login_gv);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";break; 
                    case 6: 
                    {        
                            cout<<endl;chinhsuathongtinGV(gv,login_gv);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";
                            for(int i=0;i<kh.size();i++)
                            {
                                if(kh[i].uID==login_gv.uID)
                                    kh[i].user_name=login_gv.user_name;
                            }suaKHtrongfile(kh);
                            break; 
                    }
                    case 7:
                    {
                            cout<<endl;user *login_user=new giaovien;login_user->changepw(login_gv.getpw());login_user->doimatkhau();login_gv.changepw(login_user->getpw());
                            for (int i=0;i<gv.size();i++)
                            {
                                if (gv[i].uID == login_gv.uID)
                                {
                                    gv[i]=login_gv;
                                }
                            }
                            suaGVtrongfile(gv);cout<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang...";delete login_user;break;
                    }
                    case 8: cout<<"                             ------------------Ban da dang xuat thanh cong------------------"<<endl;cout<<"Nhan ENTER de quay lai man hinh chuc nang..."<<endl;getch();system("cls");break;
                }
            } while (n!=8);
        }
    }
    while(1==1);
    system("pause");
	return 0;
}