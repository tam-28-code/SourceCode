#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

struct NhanVien {
    string maNV;
    string hoTen;
    string ngaySinh;
    string email;
    string diaChi;
    string soDienThoai;
    int soNgayCong;
    double luongNgay;
    double thucLinh;
};

struct Date { int d = 1, m = 1, y = 1970; };
struct Node 
{ NhanVien data; 
    Node* left; 
    Node* right; 
};
typedef Node* Tree;

void init(Tree& t) { t = NULL; }

// --- KIỂM TRA NGÀY SINH ---
bool parseDate(const string& s, Date& d) 
{
    int D, M, Y; char c1, c2;
    stringstream ss(s);
    if (!(ss >> D >> c1 >> M >> c2 >> Y)) return false;
    if (!((c1 == '/' && c2 == '/') || (c1 == '-' && c2 == '-'))) return false;
    if (D < 1 || D > 31 || M < 1 || M > 12 || Y < 1900) return false;
    d = { D, M, Y };
    return true;
}

// --- KIỂM TRA EMAIL ---
bool isValidEmail(const string& email) 
{
    size_t at = email.find('@');
    if (at == string::npos) return false;
    if (at == 0 || at + 1 >= email.size()) return false;
    return true;
}

// --- KIỂM TRA SỐ ĐIỆN THOẠI ---
bool isValidPhone(const string& s) 
{
    if (s.size() != 10) return false;
    return all_of(s.begin(), s.end(), ::isdigit);
}

// --- CHUYỂN CHUỖI VỀ CHỮ THƯỜNG ---
string toLowerStr(const string& s) 
{
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
}

// --- NHẬP NHÂN VIÊN ---
NhanVien nhapNhanVien() 
{
    NhanVien nv;
    cout << "Nhap ma nhan vien: ";
    getline(cin, nv.maNV);

    cout << "Nhap ho ten: ";
    getline(cin, nv.hoTen);

    string s; Date d;
    cout << "Nhap ngay sinh (dd/mm/yyyy): ";
    getline(cin, s);
    while (!parseDate(s, d)) 
    {
        cout << "Sai dinh dang! Nhap lai (dd/mm/yyyy): ";
        getline(cin, s);
    }
    nv.ngaySinh = s;

    cout << "Nhap email: ";
    getline(cin, nv.email);
    while (!isValidEmail(nv.email)) 
    {
        cout << "Email khong hop le! Phai co ky tu '@'. Nhap lai: ";
        getline(cin, nv.email);
    }

    cout << "Nhap dia chi: ";
    getline(cin, nv.diaChi);

    cout << "Nhap so dien thoai (10 chu so): ";
    getline(cin, nv.soDienThoai);
    while (!isValidPhone(nv.soDienThoai)) 
    {
        cout << "So dien thoai khong hop le! Nhap lai (10 chu so): ";
        getline(cin, nv.soDienThoai);
    }

    cout << "Nhap so ngay cong (>0): ";
    while (!(cin >> nv.soNgayCong) || nv.soNgayCong <= 0) 
    {
        cout << "So ngay cong khong hop le! Nhap lai: ";
        cin.clear(); cin.ignore(100, '\n');
    }

    cout << "Nhap luong ngay (>0): ";
    while (!(cin >> nv.luongNgay) || nv.luongNgay <= 0) 
    {
        cout << "Luong ngay khong hop le! Nhap lai: ";
        cin.clear(); cin.ignore(100, '\n');
    }

    cin.ignore();
    nv.thucLinh = nv.soNgayCong * nv.luongNgay;
    return nv;
}

// --- THÊM NODE ---
bool insertNode(Tree& t, NhanVien nv) 
{
    if (t == NULL) 
    {
        t = new Node{ nv, NULL, NULL };
        return true;
    }
    if (nv.maNV == t->data.maNV) 
    {
        cout << "Ma nhan vien bi trung!\n";
        return false;
    }
    if (nv.maNV < t->data.maNV)
        return insertNode(t->left, nv);
    else
        return insertNode(t->right, nv);
}

// --- DUYỆT TRUNG TỰ ---
void inorder(Tree t) 
{
    if (!t) return;
    inorder(t->left);
    cout << "Ma NV: " << t->data.maNV
         << " | Ho ten: " << t->data.hoTen
         << " | Thuc linh: " << t->data.thucLinh << endl;
    inorder(t->right);
}

// --- GHI FILE ---
void ghiFile(Tree t, ofstream& file) 
{
    if (!t) return;
    ghiFile(t->left, file);
    file << t->data.maNV << "," << t->data.hoTen << "," << t->data.ngaySinh << ","
         << t->data.email << "," << t->data.diaChi << "," << t->data.soDienThoai << ","
         << t->data.soNgayCong << "," << t->data.luongNgay << "," << t->data.thucLinh << "\n";
    ghiFile(t->right, file);
}

void xuatFile(Tree t) 
{
    ofstream file("DSNV.txt");
    if (file.is_open()) {
        ghiFile(t, file);
        file.close();
        cout << "Da ghi danh sach ra file DSNV.txt thanh cong!\n";
    } else {
        cout << "Khong the mo file DSNV.txt de ghi!\n";
    }
}

// --- ĐỌC FILE ---
void docFile(Tree& t, string tenFile) 
{
    ifstream file(tenFile);
    if (!file.is_open()) {
        cout << "Khong mo duoc file " << tenFile << endl;
        return;
    }
    string line;
    while (getline(file, line)) 
    {
        if (line.size() == 0) continue;
        stringstream ss(line);
        NhanVien nv;
        string temp;
        getline(ss, nv.maNV, ',');
        getline(ss, nv.hoTen, ',');
        getline(ss, nv.ngaySinh, ',');
        getline(ss, nv.email, ',');
        getline(ss, nv.diaChi, ',');
        getline(ss, nv.soDienThoai, ',');
        getline(ss, temp, ','); nv.soNgayCong = atoi(temp.c_str());
        getline(ss, temp, ','); nv.luongNgay = atof(temp.c_str());
        getline(ss, temp, ','); nv.thucLinh = atof(temp.c_str());
        insertNode(t, nv);
    }
    file.close();
}

// --- TÌM KIẾM THEO MÃ ---
void timkiem(Tree t, string macantim) 
{
    if (!t) return;
    if (t->data.maNV == macantim) {
        cout << "\n--- THONG TIN NHAN VIEN ---\n";
        cout << "Ma NV: " << t->data.maNV << endl;
        cout << "Ho ten: " << t->data.hoTen << endl;
        cout << "Ngay sinh: " << t->data.ngaySinh << endl;
        cout << "Email: " << t->data.email << endl;
        cout << "Dia chi: " << t->data.diaChi << endl;
        cout << "SDT: " << t->data.soDienThoai << endl;
        cout << "So ngay cong: " << t->data.soNgayCong << endl;
        cout << "Luong ngay: " << t->data.luongNgay << endl;
        cout << "Thuc linh: " << t->data.thucLinh << endl;
    }
    if (macantim < t->data.maNV) timkiem(t->left, macantim);
    else timkiem(t->right, macantim);
}

// --- TÌM KIẾM THEO TÊN ---
void timkiemtheoten(Tree& t, const string& ten) 
{
    if (!t) return;
    timkiemtheoten(t->left, ten);
    string hoTenLower = toLowerStr(t->data.hoTen);
    string tenLower = toLowerStr(ten);
    if (hoTenLower.find(tenLower) != string::npos) 
    {
        cout << "\n------------------------------\n";
        cout << "Ma NV: " << t->data.maNV << endl;
        cout << "Ho ten: " << t->data.hoTen << endl;
        cout << "Ngay sinh: " << t->data.ngaySinh << endl;
        cout << "Email: " << t->data.email << endl;
        cout << "Dia chi: " << t->data.diaChi << endl;
        cout << "SDT: " << t->data.soDienThoai << endl;
        cout << "So ngay cong: " << t->data.soNgayCong << endl;
        cout << "Luong ngay: " << t->data.luongNgay << endl;
        cout << "Thuc linh: " << t->data.thucLinh << endl;
    }
    timkiemtheoten(t->right, ten);
}

// --- CHỨC NĂNG KHÁC ---
double timMinThucLinh(Tree t) 
{
    if (!t) return 1e18;
    return min({ t->data.thucLinh, timMinThucLinh(t->left), timMinThucLinh(t->right) });
}

void xuatNVLuongThap(Tree t, double minVal) 
{
    if (!t) return;
    xuatNVLuongThap(t->left, minVal);
    if (t->data.thucLinh == minVal)
        cout << t->data.maNV << " | " << t->data.hoTen << " | " << t->data.thucLinh << endl;
    xuatNVLuongThap(t->right, minVal);
}

void duyetCayLuu(Tree t, vector<NhanVien>& ds) 
{
    if (!t) return;
    duyetCayLuu(t->left, ds);
    ds.push_back(t->data);
    duyetCayLuu(t->right, ds);
}

void sapXepGiamTheoThucLinh(vector<NhanVien>& ds) 
{
    sort(ds.begin(), ds.end(), [](const NhanVien& a, const NhanVien& b) {
        return a.thucLinh > b.thucLinh;
    });
}

void ghiFileSapXep(Tree t) 
{
    vector<NhanVien> ds;
    duyetCayLuu(t, ds);
    sapXepGiamTheoThucLinh(ds);
    ofstream out("DSNV_SAPXEP.txt");
    if (!out) { cout << "Loi: khong the tao file DSNV_SAPXEP.txt!\n"; return; }
    for (auto& nv : ds) {
        out << nv.maNV << "," << nv.hoTen << "," << nv.ngaySinh << ","
            << nv.email << "," << nv.diaChi << "," << nv.soDienThoai << ","
            << nv.soNgayCong << "," << nv.luongNgay << "," << nv.thucLinh << "\n";
    }
    out.close();
    cout << "Da sap xep giam dan theo thuc linh va luu vao DSNV_SAPXEP.txt!\n";
}

void timNode(Tree& p, Tree& q) 
{
    if (q->right != NULL) timNode(p, q->right);
    else { p->data = q->data; p = q; q = q->left; }
}

bool xoaNode(Tree& t, string maNV) 
{
    if (!t) return false;
    if (maNV < t->data.maNV) return xoaNode(t->left, maNV);
    else if (maNV > t->data.maNV) return xoaNode(t->right, maNV);
    else {
        Node* p = t;
        if (t->left == NULL) t = t->right;
        else if (t->right == NULL) t = t->left;
        else timNode(p, t->left);
        delete p;
        return true;
    }
}

void ghiFiled(Tree t, ofstream& file) 
{
    if (!t) return;
    ghiFiled(t->left, file);
    file << "Ma NV: " << t->data.maNV << endl;
    file << "Ho ten: " << t->data.hoTen << endl;
    file << "Ngay sinh: " << t->data.ngaySinh << endl;
    file << "Email: " << t->data.email << endl;
    file << "Dia chi: " << t->data.diaChi << endl;
    file << "So dien thoai: " << t->data.soDienThoai << endl;
    file << "So ngay cong: " << t->data.soNgayCong << endl;
    file << "Luong ngay: " << t->data.luongNgay << endl;
    file << "Thuc linh: " << t->data.thucLinh << endl;
    file << "-----------------------------\n";
    ghiFiled(t->right, file);
}

void xoaVaGhiFile(Tree& t) 
{
    string ma;
    cout << "Nhap ma nhan vien can xoa: ";
    getline(cin, ma);
    if (xoaNode(t, ma)) {
        ofstream file("DSNV_XOA.txt");
        if (file.is_open()) {
            ghiFiled(t, file);
            file.close();
            cout << "Da xoa nhan vien va ghi DSNV_XOA.txt!\n";
        } else cout << "Khong the mo file DSNV_XOA.txt!\n";
    } else cout << "Khong tim thay nhan vien voi ma " << ma << endl;
}
//cau 8
void themNhanVienMoi(Tree& t)
{
    cout << "\n--- Nhap thong tin nhan vien moi ---\n";
       NhanVien nvMoi = nhapNhanVien();

    if (!insertNode(t, nvMoi)) {
        cout << "Them that bai (ma nhan vien bi trung)!\n";
        return;
    }
{ ofstream output("DSNV_THEM.txt");
    if (!output.is_open()) {
        cout << "Khong mo duoc file DSNV_THEM.txt\n";
        return;
    }
    ghiFile(t, output);
    ofstream out2("DSNV.txt");
    if (!out2.is_open()) { cout << "Khong mo duoc DSNV.txt\n"; return; }
    ghiFile(t, out2);
}
    cout << "Da them nhan vien moi va ghi danh sach vao DSNV_THEM.txt !\n";
}

// cau 9
Node* findByMa(Tree t, const string& ma) {
    if (!t) return nullptr;
    if (ma == t->data.maNV) return t;
    if (ma < t->data.maNV) return findByMa(t->left, ma);
    return findByMa(t->right, ma);
}


static inline string getlineAllowEmpty(const string& prompt) {
    cout << prompt;
    string s; getline(cin, s);
    return s;
}

bool suaNhanVienTheoMa(Tree t) {
    cout << "Nhap ma nhan vien can sua: ";
    string ma; getline(cin, ma);

    Node* p = findByMa(t, ma);
    if (!p) {
        cout << "Khong tim thay nhan vien co ma " << ma << "\n";
        return false;
    }

    // Hiển thị thông tin hiện tại
    cout << "\n--- Thong tin hien tai ---\n";
    cout << "Ma NV: " << p->data.maNV << "\n";
    cout << "Ho ten: " << p->data.hoTen << "\n";
    cout << "Ngay sinh: " << p->data.ngaySinh << "\n";
    cout << "Email: " << p->data.email << "\n";
    cout << "Dia chi: " << p->data.diaChi << "\n";
    cout << "SDT: " << p->data.soDienThoai << "\n";
    cout << "So ngay cong: " << p->data.soNgayCong << "\n";
    cout << "Luong ngay: " << p->data.luongNgay << "\n";
    cout << "Thuc linh: " << p->data.thucLinh << "\n\n";

    //  Họ tên
    string s = getlineAllowEmpty("Nhap ho ten moi (Enter de giu nguyen): ");
    if (!s.empty()) p->data.hoTen = s;

    // Ngày sinh
    s = getlineAllowEmpty("Nhap ngay sinh moi dd/mm/yyyy (Enter de giu nguyen): ");
    if (!s.empty()) {
        Date d;
        while (!parseDate(s, d)) {
            cout << "Sai dinh dang. Nhap lai dd/mm/yyyy (hoac Enter de bo qua): ";
            string tmp; getline(cin, tmp);
            if (tmp.empty()) { s.clear(); break; } // bỏ qua
            s = tmp;
        }
        if (!s.empty()) p->data.ngaySinh = s;
    }

    // Email
    s = getlineAllowEmpty("Nhap email moi (Enter de giu nguyen): ");
    if (!s.empty()) {
        while (!isValidEmail(s)) {
            cout << "Email khong hop le. Nhap lai (hoac Enter de bo qua): ";
            string tmp; getline(cin, tmp);
            if (tmp.empty()) { s.clear(); break; }
            s = tmp;
        }
        if (!s.empty()) p->data.email = s;
    }

    // Địa chỉ
    s = getlineAllowEmpty("Nhap dia chi moi (Enter de giu nguyen): ");
    if (!s.empty()) p->data.diaChi = s;

    // Số điện thoại
    s = getlineAllowEmpty("Nhap so dien thoai moi 10 so (Enter de giu nguyen): ");
    if (!s.empty()) {
        while (!isValidPhone(s)) {
            cout << "SDT khong hop le. Nhap lai (hoac Enter de bo qua): ";
            string tmp; getline(cin, tmp);
            if (tmp.empty()) { s.clear(); break; }
            s = tmp;
        }
        if (!s.empty()) p->data.soDienThoai = s;
    }

    // Số ngày công
    cout << "Nhap so ngay cong moi (>0, hoac 0 de giu nguyen): ";
    int snc;
    while (!(cin >> snc) || snc < 0) {
        cout << "Khong hop le. Nhap lai (>0, hoac 0 de giu nguyen): ";
        cin.clear(); cin.ignore(100, '\n');
    }
    if (snc > 0) p->data.soNgayCong = snc;

    // Lương ngày
    cout << "Nhap luong ngay moi (>0, hoac 0 de giu nguyen): ";
    double ln;
    while (!(cin >> ln) || ln < 0) {
        cout << "Khong hop le. Nhap lai (>0, hoac 0 de giu nguyen): ";
        cin.clear(); cin.ignore(100, '\n');
    }
    if (ln > 0) p->data.luongNgay = ln;

    cin.ignore(); 

    // Cập nhật thực lĩnh
    p->data.thucLinh = p->data.soNgayCong * p->data.luongNgay;

    cout << "Da cap nhat thong tin nhan vien.\n";
    return true;
}


void suaVaGhiFile(Tree& t) {
    if (suaNhanVienTheoMa(t)) {
        ofstream f("DSNV_SUA.txt");
        if (!f.is_open()) {
            cout << "Khong the mo file DSNV_SUA.txt de ghi!\n";
            return;
        }
        ghiFiled(t, f);
        f.close();
        cout << "Da ghi danh sach sau khi sua vao DSNV_SUA.txt\n";
    }
}


int main() 
{
    Tree t, t2;
    init(t); init(t2);
    int n;
    cout << "Nhap so luong nhan vien: ";
    while (!(cin >> n) || n < 0) 
    {
        cout << "Nhap so luong hop le: ";
        cin.clear(); cin.ignore(100, '\n');
    }
    cin.ignore();
    for (int i = 0; i < n; i++) 
    {
        cout << "\n--- Nhap nhan vien thu " << i + 1 << " ---\n";
        NhanVien nv = nhapNhanVien();
        insertNode(t, nv);
    }
    xuatFile(t);
    cout << "\n=== Doc danh sach tu file DSNV.txt ===\n";
    docFile(t2, "DSNV.txt");
    inorder(t2);

    while (true) 
    {
        cout << "\n======= MENU =======\n";
        cout << "1. Nhap danh sach nhan vien va ghi ra file DSNV.txt\n";
        cout << "2. Doc danh sach tu file DSNV.txt va xuat ra man hinh\n";
        cout << "3. Tim kiem theo ma nhan vien\n";
        cout << "4. Tim kiem theo ho ten\n";
        cout << "5. Xuat danh sach nhan vien co thuc linh thap nhat\n";
        cout << "6. Sap xep giam theo thuc linh\n";
        cout << "7. Xoa 1 nhan vien theo ma roi ghi ra file DSNV_XOA.txt\n";
        cout << "8. Them nhan vien moi vao file DSNV_THEM.txt\n";
        cout << "9. Sua 1 nhan vien theo ma roi ghi ra file DSNV_SUA.txt\n";
        cout << "0. Thoat\n";
        cout << "====================\n";
        cout << "Nhap lua chon: ";
        int chon; 
        if (!(cin >> chon)) 
        {
            cin.clear(); cin.ignore(100, '\n');
            cout << "Lua chon khong hop le. Thu lai.\n";
            continue;
        }
        cin.ignore();

        if (chon == 1) 
        {
            int m; cout << "Nhap so luong nhan vien: ";
            while (!(cin >> m) || m < 0) 
            {
                cout << "Nhap so luong hop le: ";
                cin.clear(); cin.ignore(100, '\n');
            }
            cin.ignore();
            for (int i = 0; i < m; i++) 
            {
                cout << "\n--- Nhap nhan vien thu " << i + 1 << " ---\n";
                NhanVien nv = nhapNhanVien();
                insertNode(t, nv);
            }
            xuatFile(t);
        } 
        else if (chon == 2) 
        {
            init(t2);
            docFile(t2, "DSNV.txt");
            cout << "\n=== Danh sach nhan vien ===\n";
            inorder(t2);
        } 
        else if (chon == 3) 
        {
            string ma; cout << "Nhap ma nhan vien can tim: "; getline(cin, ma);
            timkiem(t2, ma);
        } 
        else if (chon == 4) 
        {
            string ten; cout << "Nhap ho ten (hoac chuoi ten) can tim: "; getline(cin, ten);
            cout << "\n--- Ket qua tim kiem theo ten ---\n";
            timkiemtheoten(t2, ten);
        } 
        else if (chon == 5) 
        {
            double minTL = timMinThucLinh(t2);
            if (minTL > 1e17) {
                cout << "Danh sach rong.\n";
            } else {
                cout << "\n--- NHAN VIEN CO THUC LINH THAP NHAT ---\n";
                xuatNVLuongThap(t2, minTL);
            }
        } 
        else if (chon == 6) 
        {
            ghiFileSapXep(t2);
        }
         else if (chon == 7) 
        {
            xoaVaGhiFile(t2);
        } 
        else if (chon == 8) 
        {
            cout << "\n--- Nhap thong tin nhan vien moi ---\n";
            init(t2);
            docFile(t2, "DSNV.txt");

            themNhanVienMoi(t2);
        } 
        else if (chon == 9) 
		{
    		suaVaGhiFile(t2);
		}

        else if (chon == 0) 
        {
            cout << "Thoat chuong trinh.\n";
            break;
        } 
        else 
        {
            cout << "Lua chon khong hop le. Vui long chon lai.\n";
        }
    }

    return 0;
}
