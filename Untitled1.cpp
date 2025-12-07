#include <iostream>
#include <string>
#include <vector>  // Dùng vector thay vì m?ng d? co giãn kích thu?c d?ng
#include <fstream> // Thu vi?n d?c ghi file

using namespace std;

// 1. Ð?NH NGHIA C?U TRÚC SINH VIÊN
struct SinhVien {
    string hoTen;
    string maSV;
    float diem;
};

// Danh sách sinh viên (dùng vector qu?n lý)
vector<SinhVien> dsSV; 

// 2. HÀM NH?P SINH VIÊN M?I
void ThemSV() {
    SinhVien sv;
    cout << "\n--- NHAP THONG TIN SINH VIEN ---\n";
    
    // X? lý trôi l?nh (quan tr?ng khi nh?p chu?i sau s?)
    cin.ignore(); 
    
    cout << "Nhap ho ten: ";
    getline(cin, sv.hoTen); // Dùng getline d? nh?p du?c d?u cách
    
    cout << "Nhap Ma SV: ";
    getline(cin, sv.maSV);
    
    cout << "Nhap diem: ";
    cin >> sv.diem;
    
    dsSV.push_back(sv); // Ð?y sinh viên vào danh sách vector
    cout << "-> Da them thanh cong!\n";
}

// 3. HÀM HI?N TH? DANH SÁCH
void HienThi() {
    cout << "\n--- DANH SACH SINH VIEN ---\n";
    cout << "Tong so: " << dsSV.size() << " sinh vien.\n";
    for (int i = 0; i < dsSV.size(); i++) {
        cout << i+1 << ". " << dsSV[i].hoTen 
             << " - " << dsSV[i].maSV 
             << " - Diem: " << dsSV[i].diem << endl;
    }
    cout << "---------------------------\n";
}

// 4. HÀM GHI FILE (SAVE)
void LuuFile() {
    ofstream fileOut; 
    fileOut.open("danhsach.txt"); // M? file d? ghi
    
    if (!fileOut.is_open()) {
        cout << "Loi: Khong mo duoc file de ghi!\n";
        return;
    }

    // Ghi s? lu?ng sinh viên vào dòng d?u tiên (d? lúc d?c bi?t mà vòng l?p)
    fileOut << dsSV.size() << endl;

    for (int i = 0; i < dsSV.size(); i++) {
        fileOut << dsSV[i].hoTen << endl;
        fileOut << dsSV[i].maSV << endl;
        fileOut << dsSV[i].diem << endl;
    }

    cout << "-> Da luu vao file 'danhsach.txt' thanh cong!\n";
    fileOut.close();
}

// 5. HÀM Ð?C FILE (LOAD)
void DocFile() {
    ifstream fileIn;
    fileIn.open("danhsach.txt"); // M? file d? d?c
    
    if (!fileIn.is_open()) {
        return; // N?u chua có file thì thôi, không làm gì c?
    }

    int soLuong;
    fileIn >> soLuong; // Ð?c dòng d?u tiên d? l?y s? lu?ng
    fileIn.ignore();   // B? qua ký t? xu?ng dòng th?a

    dsSV.clear(); // Xóa danh sách cu trong RAM di d? n?p m?i

    for (int i = 0; i < soLuong; i++) {
        SinhVien sv;
        getline(fileIn, sv.hoTen);
        getline(fileIn, sv.maSV);
        fileIn >> sv.diem;
        fileIn.ignore(); // B? qua xu?ng dòng sau khi d?c s?
        
        dsSV.push_back(sv);
    }
    
    cout << "-> Da load du lieu tu file len (" << dsSV.size() << " SV)!\n";
    fileIn.close();
}

int main() {
    // T? d?ng load d? li?u cu khi v?a m? chuong trình
    DocFile();

    int chon;
    while (true) {
        cout << "\n=== MENU QUAN LY SINH VIEN ===\n";
        cout << "1. Them sinh vien\n";
        cout << "2. Hien thi danh sach\n";
        cout << "3. Luu vao File\n";
        cout << "0. Thoat\n";
        cout << "Nhap lua chon: ";
        cin >> chon;

        switch (chon) {
            case 1: ThemSV(); break;
            case 2: HienThi(); break;
            case 3: LuuFile(); break;
            case 0: 
                cout << "Tam biet!"; 
                return 0;
            default: cout << "Nhap sai, vui long nhap lai!\n";
        }
    }
    return 0;
}
