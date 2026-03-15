#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
using namespace std;

struct Service {
    string modelMobil;
    string merekMobil;
    string kendala;
    string montir;
    string tanggal;
    string namaCustomer;
    string nohp;
    Service* next;
};

struct Customer {
    string nama;
    int umur;
    string gender;
    string nohp;
    string alamat;

    Customer* next;
    Customer* prev;
};

struct Montir {
    string nama;
    Montir* next;
};

Customer* headCustomer = NULL;
Customer* tailCustomer = NULL;

Service* headQueue = NULL;
Service* tailQueue = NULL;

Service* headDone = NULL;

Montir* headMontir = NULL;

Service* headCanceled = NULL; 

string getTanggal() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    string bulan[]={"Jan","Feb","Mar","Apr","Mei","Jun","Jul","Agu","Sep","Okt","Nov","Des"};
    return to_string(ltm->tm_mday)+"-"+bulan[ltm->tm_mon]+"-"+to_string(1900+ltm->tm_year);
}

Customer* cariCustomer(string nama){
    Customer* scanner=headCustomer;
    while(scanner!=NULL){
        if(scanner->nama==nama) return scanner;
        scanner=scanner->next;
    }
    return NULL;
}

void tambahCustomer(string nama,int umur,string gender,string nohp,string alamat){
    Customer* baru=new Customer{nama,umur,gender,nohp,alamat,NULL,NULL};
    if(headCustomer==NULL){
        headCustomer=tailCustomer=baru;
    }else{
        tailCustomer->next=baru;
        baru->prev=tailCustomer;
        tailCustomer=baru;
    }
}

void enqueueService(Service* baru){
    if(headQueue==NULL){
        headQueue=tailQueue=baru;
    }else{
        tailQueue->next=baru;
        tailQueue=baru;
    }
}

Service* dequeueService(Service* target, Service* prev) {
    if(prev == NULL) {
        headQueue = target->next; 
    } else {
        prev->next = target->next; 
    }

    if(target == tailQueue) {
        tailQueue = prev; 
    }

    target->next = NULL; 
    return target;
}

void tambahDone(Service* data){
    data->next=headDone;
    headDone=data;
}

void pushCanceled(Service* data){
    data->next = headCanceled;
    headCanceled = data;
}

Service* popCanceled(){
    if(headCanceled == NULL) return NULL;
    Service* temp = headCanceled;
    headCanceled = headCanceled->next;
    temp->next = NULL;
    return temp;
}

void saveMontir() {
    ofstream file("montir.txt");
    Montir* temp = headMontir;
    while(temp != NULL){
        file << temp->nama << endl;
        temp = temp->next;
    }
    file.close();
}

void loadMontir() {
    ifstream file("montir.txt");
    
    if(!file.is_open()) {
        ofstream out("montir.txt");
        string defaultMontir[] = {"Suby", "Farhan", "Dimas", "Aldo", "Rafi"};
        
        for(int i = 0; i < 5; i++) {
            out << defaultMontir[i] << endl;
            
            Montir* baru = new Montir{defaultMontir[i], NULL};
            if(headMontir == NULL) {
                headMontir = baru;
            } else {
                Montir* temp = headMontir;
                while(temp->next != NULL) temp = temp->next;
                temp->next = baru;
            }
        }
        out.close();
        return;
    }

    string nama;
    while(getline(file, nama)){
        if(nama == "") continue;
        
        Montir* baru = new Montir{nama, NULL};
        if(!headMontir){
            headMontir = baru;
        }else{
            Montir* curr = headMontir;
            while(curr->next != NULL) curr = curr->next;
            curr->next = baru;
        }
    }
    file.close();
    
    if (headMontir == NULL) {
        ofstream out("montir.txt");
        string defaultMontir[] = {"Suby", "Farhan", "Dimas", "Aldo", "Rafi"};
        
        for(int i = 0; i < 5; i++) {
            out << defaultMontir[i] << endl;
            
            Montir* baru = new Montir{defaultMontir[i], NULL};
            if(headMontir == NULL) headMontir = baru;
            else {
                Montir* temp = headMontir;
                while(temp->next != NULL) temp = temp->next;
                temp->next = baru;
            }
        }
        out.close();
    }
}

void saveToFile(){
    ofstream file("servis.txt");
    Service* temp;
    file<<"====== LOGNUTS SERVICE DATA ======\n\n";

    temp=headQueue;
    while(temp!=NULL){
        file<<"---QUEUE---\n";
        file<<"Nama        : "<<temp->namaCustomer<<endl;
        file<<"No HP       : "<<temp->nohp<<endl;
        file<<"Model Mobil : "<<temp->modelMobil<<endl;
        file<<"Merek Mobil : "<<temp->merekMobil<<endl;
        file<<"Kendala     : "<<temp->kendala<<endl;
        file<<"Montir      : "<<temp->montir<<endl;
        file<<"Tanggal     : "<<temp->tanggal<<endl;
        file<<"-----------------------\n";
        temp=temp->next;
    }

    temp=headDone;
    while(temp!=NULL){
        file<<"---DONE---\n";
        file<<"Nama        : "<<temp->namaCustomer<<endl;
        file<<"No HP       : "<<temp->nohp<<endl;
        file<<"Model Mobil : "<<temp->modelMobil<<endl;
        file<<"Merek Mobil : "<<temp->merekMobil<<endl;
        file<<"Kendala     : "<<temp->kendala<<endl;
        file<<"Montir      : "<<temp->montir<<endl;
        file<<"Tanggal     : "<<temp->tanggal<<endl;
        file<<"-----------------------\n";
        temp=temp->next;
    }
    file.close();
}

string ambilData(string line){
    return line.substr(line.find(":")+2);
}

void loadFromFile(){
    ifstream file("servis.txt");
    if(!file.is_open()) return;
    string line;
    while(getline(file,line)){
        if(line=="---QUEUE---" || line=="---DONE---"){
            string status=line;
            Service* baru=new Service;

            getline(file,line); baru->namaCustomer=ambilData(line);
            getline(file,line); baru->nohp=ambilData(line);
            getline(file,line); baru->modelMobil=ambilData(line);
            getline(file,line); baru->merekMobil=ambilData(line);
            getline(file,line); baru->kendala=ambilData(line);
            getline(file,line); baru->montir=ambilData(line);
            getline(file,line); baru->tanggal=ambilData(line);
            getline(file,line); 
            baru->next=NULL;

            if(status=="---QUEUE---") enqueueService(baru);
            else tambahDone(baru);
        }
    }
    file.close();
}

void saveCustomer(){
    ofstream file("pelanggan.txt");
    Customer* temp=headCustomer;
    while(temp!=NULL){
        file<<temp->nama<<endl;
        file<<temp->umur<<endl;
        file<<temp->gender<<endl;
        file<<temp->nohp<<endl;
        file<<temp->alamat<<endl;
        file<<"---"<<endl;
        temp=temp->next;
    }
    file.close();
}

void loadCustomer(){
    ifstream file("pelanggan.txt");
    if(!file.is_open()) return;
    string nama,gender,nohp,alamat,line;
    int umur;
    while(true){
        if(!getline(file,nama)) break;
        file>>umur; file.ignore();
        getline(file,gender);
        getline(file,nohp);
        getline(file,alamat);
        getline(file,line);
        tambahCustomer(nama,umur,gender,nohp,alamat);
    }
    file.close();
}

string pilihMontir() {
    if(headMontir == NULL) {
        cout << "Belum ada data montir! Mohon tambahkan di menu Admin.\n";
        return "Unknown";
    }
    cout<<"Pilih Montir:\n";
    Montir* mTemp = headMontir;
    int idx = 1;
    while(mTemp != NULL) {
        cout << idx << ". " << mTemp->nama << endl;
        mTemp = mTemp->next;
        idx++;
    }
    cout<<"Pilihan: ";
    int pilihanIndex;
    cin>>pilihanIndex; cin.ignore();

    mTemp = headMontir;
    for(int i=1; i<pilihanIndex && mTemp!=NULL; i++){
        mTemp = mTemp->next;
    }
    
    if(mTemp != NULL) return mTemp->nama;
    return "Unknown";
}

void servisBaru(){
    string nama,gender,nohp,alamat;
    string model,merek,kendala,montir;
    int umur;

    cout<<"====== New Service ======\n";
    cout<<"Nama Pelanggan : "; getline(cin,nama);
    Customer* cust=cariCustomer(nama);

    if(cust==NULL){
        cout<<"Umur   : ";cin>>umur;cin.ignore();
        cout<<"Gender : ";getline(cin,gender);
        cout<<"No HP  : ";getline(cin,nohp);
        cout<<"Alamat : ";getline(cin,alamat);

        tambahCustomer(nama,umur,gender,nohp,alamat);
        saveCustomer();
        cust=cariCustomer(nama);
    }

    cout<<"Model Mobil : "; getline(cin,model);
    cout<<"Merek Mobil : "; getline(cin,merek);
    cout<<"Kendala     : "; getline(cin,kendala);
    cout<<"Tanggal Masuk Bengkel: " << getTanggal() << endl;

    montir = pilihMontir();

    Service* baru=new Service{model, merek, kendala, montir, getTanggal(), nama, cust->nohp, NULL};
    enqueueService(baru);
    saveToFile();

    int antrianKe = 1;
    Service* scanner = headQueue;
    while(scanner != NULL && scanner != baru) {
        antrianKe++;
        scanner = scanner->next;
    }
    cout<<"\n*Servis sudah tercatat, nomor antrian "<<nama<<" adalah: "<<antrianKe<<"*\n";
    cout<<"Press any key to go back...\n";
    cin.get();
}

void tampilAntrian(string namaCustomer) {
    Service* scanner = headQueue;
    cout << "====== All Services ======\n";
    if(scanner == NULL) cout << "Antrian Kosong.\n";
    
    while(scanner!=NULL){
        cout<<"Model Mobil       : "<<scanner->modelMobil<<endl;
        cout<<"Merek Mobil       : "<<scanner->merekMobil<<endl;
        cout<<"Kendala           : "<<scanner->kendala<<endl;
        cout<<"Montir            : "<<scanner->montir<<endl;
        cout<<"Nama Pelanggan    : "<<scanner->namaCustomer<<endl;
        cout<<"No Telp Pelanggan : "<<scanner->nohp<<endl;
        cout<<endl;
        scanner=scanner->next;
    }

    if(namaCustomer != "") {
        scanner = headQueue;
        int noAntrian = 1;
        bool found = false;
        while(scanner != NULL) {
            if(scanner->namaCustomer == namaCustomer) {
                cout << "Servis " << scanner->modelMobil << " Anda berada di antrian ke-" << noAntrian << "\n";
                found = true;
            }
            noAntrian++;
            scanner = scanner->next;
        }
        if(!found) cout << "Anda belum memiliki servis dalam antrian.\n";
    }
    cout<<"Press any key to go back...\n";
    cin.get();
}

void riwayatCustomer(string loginName = ""){
    string nama = loginName;
    cout<<"====== Riwayat Servis Anda ======\n";
    if(nama == "") {
        cout<<"Masukkan Nama: ";
        getline(cin,nama);
    }

    Service* scanner=headDone;
    bool found = false;
    while(scanner!=NULL){
        if(scanner->namaCustomer==nama){
            cout<<"Model Mobil       : "<<scanner->modelMobil<<endl;
            cout<<"Merek Mobil       : "<<scanner->merekMobil<<endl;
            cout<<"Kendala           : "<<scanner->kendala<<endl;
            cout<<"Montir            : "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk     : "<<scanner->tanggal<<endl;
            cout<<"Nama Pelanggan    : "<<scanner->namaCustomer<<endl;
            cout<<"No Telp Pelanggan : "<<scanner->nohp<<endl;
            cout<<"=========================\n";
            found = true;
        }
        scanner=scanner->next;
    }
    if(!found) cout << "Belum ada riwayat servis yang selesai.\n";
    cout<<"Press any key to go back...\n";
    cin.get();
}

void riwayatMontir(){
    cout<<"====== Riwayat Kerja Montir ======\n";
    string target = pilihMontir();
    if(target == "Unknown") return;

    Service* scanner=headDone;
    cout<<"\n====== Jobs "<<target<<" ======\n";
    bool found = false;
    while(scanner!=NULL){
        if(scanner->montir==target){
            cout<<"Model Mobil       : "<<scanner->modelMobil<<endl;
            cout<<"Merek Mobil       : "<<scanner->merekMobil<<endl;
            cout<<"Kendala           : "<<scanner->kendala<<endl;
            cout<<"Montir            : "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk     : "<<scanner->tanggal<<endl;
            cout<<"Nama Pelanggan    : "<<scanner->namaCustomer<<endl;
            cout<<"No Telp Pelanggan : "<<scanner->nohp<<endl;
            cout<<"=========================\n";
            found = true;
        }
        scanner=scanner->next;
    }
    if(!found) cout << "Belum ada pekerjaan selesai untuk montir ini.\n";
    cout<<"Press any key to go back...\n";
    cin.get();
}

void selesaikanService(){
    if(headQueue==NULL){
        cout<<"Tidak ada servis\n"; return;
    }
    cout<<"====== Jobs Done ======\n";
    string target = pilihMontir(); // Pemanggilan fungsi yang sudah diubah namanya
    if(target == "Unknown") return;

    Service* scanner=headQueue;
    Service* prev=NULL;

    while(scanner!=NULL){
        if(scanner->montir==target){
            cout<<"\nModel Mobil       : "<<scanner->modelMobil<<endl;
            cout<<"Merek Mobil       : "<<scanner->merekMobil<<endl;
            cout<<"Kendala           : "<<scanner->kendala<<endl;
            cout<<"Montir            : "<<scanner->montir<<endl;
            cout<<"Tanggal Masuk     : "<<scanner->tanggal<<endl;
            cout<<"Nama Pelanggan    : "<<scanner->namaCustomer<<endl;
            cout<<"No Telp Pelanggan : "<<scanner->nohp<<endl;

            string jawab;
            cout<<"\nApakah servis ini sudah selesai?(yes/no): ";
            getline(cin,jawab);

            if(jawab=="yes" || jawab=="Yes"){
                Service* completedService = dequeueService(scanner, prev);
                tambahDone(completedService);
                saveToFile();
                cout<<"*Pekerjaan diselesaikan*\n";
            }
            return;
        }
        prev=scanner;
        scanner=scanner->next;
    }
    cout<<"Tidak ada servis untuk montir tersebut dalam antrian.\n";
}

void menuAdmin(){
    int pilih;
    do{
        cout<<"\n====== Welcome to Lognuts (Admin) ======\n";
        cout<<"1. Servis\n2. Pelanggan Baru\n3. Montir Baru\n4. Keluar\n";
        cout<<"Pilihan: ";
        cin>>pilih; cin.ignore();

        if(pilih==1){
            int sub;
            cout<<"1.Semua Servis Singkat\n2.Servis Baru\n3.Selesaikan Pekerjaan\n4.Riwayat Kerja Montir\n";
            cout<<"Pilihan:"; cin>>sub; cin.ignore();

            if(sub==1) tampilAntrian("");
            else if(sub==2) servisBaru();
            else if(sub==3) selesaikanService();
            else if(sub==4) riwayatMontir();
        }
        else if(pilih==2){
            string nama,nohp,alamat,gender;
            int umur;
            cout<<"Nama Pelanggan: "; getline(cin,nama);
            cout<<"No Telp Pelanggan: "; getline(cin,nohp);
            cout<<"Alamat: "; getline(cin,alamat);
            cout<<"Umur: "; cin>>umur; cin.ignore();
            cout<<"Gender: "; getline(cin,gender);

            tambahCustomer(nama,umur,gender,nohp,alamat);
            saveCustomer();
            cout<<"*Pelanggan baru telah terdaftar*\n";
        }
        else if(pilih==3){
            string namaMontirBaru;
            cout << "====== New Mechanic ======\n";
            cout << "Masukkan Nama montir baru\nNama: ";
            getline(cin, namaMontirBaru);
            
            bool isExist = false;
            Montir* check = headMontir;
            while(check != NULL) {
                if(check->nama == namaMontirBaru) { isExist = true; break; }
                check = check->next;
            }

            if(isExist) {
                cout << "*" << namaMontirBaru << " sudah terdaftar sebagai montir*\n";
            } else {
                Montir* baru = new Montir{namaMontirBaru, NULL};
                if(headMontir == NULL) {
                    headMontir = baru;
                } else {
                    Montir* temp = headMontir;
                    while(temp->next != NULL) temp = temp->next;
                    temp->next = baru;
                }
                saveMontir();
                cout << "*" << namaMontirBaru << " telah ditambahkan ke daftar montir*\n";
            }
            cout << "Press any key to go back...\n";
            cin.get();
        }
    }while(pilih!=4);
}

void menuCustomer(string namaUser, string noTelpUser) {
    int pilihan;
    do {
        cout << "\n====== Welcome " << namaUser << " ======\n";
        cout << "Pilih menu:\n";
        cout << "1. Antrian Anda\n";
        cout << "2. Booking Servis\n";
        cout << "3. Batalkan Servis\n";
        cout << "4. Undo Pembatalan\n";
        cout << "5. Riwayat Servis\n";
        cout << "6. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan; cin.ignore();

        if (pilihan == 1) {
            tampilAntrian(namaUser);
        }
        else if (pilihan == 2) {
            string model, merek, kendala, montir, tgl;
            cout << "====== New Service ======\n";
            cout << "Model Mobil: "; getline(cin, model);
            cout << "Merek Mobil: "; getline(cin, merek);
            cout << "Kendala: "; getline(cin, kendala);
            cout << "Tanggal Masuk Bengkel (Ketik '-' untuk hari ini): "; 
            getline(cin, tgl);
            if(tgl == "-") tgl = getTanggal();
            
            bool ditambahkanKeLama = false;
            Service* sQueue = headQueue;
            while(sQueue != NULL) {
                if(sQueue->namaCustomer == namaUser && sQueue->modelMobil == model) {
                    cout << "Mobil ini sudah dibengkel anda ingin menambahkan kendala ini kepada servis tersebut (yes/no): ";
                    string jawab; getline(cin, jawab);
                    if(jawab == "yes" || jawab == "Yes") {
                        sQueue->kendala += " + " + kendala;
                        ditambahkanKeLama = true;
                        
                        int qLama = 1;
                        Service* tempq = headQueue;
                        while(tempq != sQueue) { qLama++; tempq = tempq->next; }
                        cout << "*Kendala sudah diupdate, nomor antrian anda adalah: " << qLama << "*\n";
                        saveToFile();
                        break;
                    }
                }
                sQueue = sQueue->next;
            }

            if(!ditambahkanKeLama) {
                montir = pilihMontir();
                Service* baru = new Service{model, merek, kendala, montir, tgl, namaUser, noTelpUser, NULL};
                enqueueService(baru);
                saveToFile();
                
                int antrianKe = 1;
                Service* scanner = headQueue;
                while(scanner != NULL && scanner != baru) { antrianKe++; scanner = scanner->next; }
                cout << "*Servis sudah tercatat, nomor antrian anda adalah: " << antrianKe << "*\n";
            }
            cout << "Press any key to go back...\n";
            cin.get();
        }
        else if (pilihan == 3) {
            cout << "====== Cancel Service ======\n";
            Service* s = headQueue;
            Service* p = NULL;
            int counter = 1;
            int userMilik[20]; 
            Service* targetServis[20];
            Service* targetPrev[20];
            int jmlMobil = 0;

            while(s != NULL) {
                if(s->namaCustomer == namaUser) {
                    jmlMobil++;
                    userMilik[jmlMobil] = counter;
                    targetServis[jmlMobil] = s;
                    targetPrev[jmlMobil] = p;
                    cout << jmlMobil << ". Servis Ke-" << jmlMobil << ":\n";
                    cout << "   Model Mobil: " << s->modelMobil << "\n";
                    cout << "   Merek Mobil: " << s->merekMobil << "\n";
                    cout << "   Kendala    : " << s->kendala << "\n";
                    cout << "   Montir     : " << s->montir << "\n";
                }
                p = s;
                s = s->next;
                counter++;
            }

            if(jmlMobil == 0) {
                cout << "Anda tidak memiliki servis di antrian yang bisa dibatalkan.\n";
            } else {
                cout << "Pilih Mobil yang ingin dibatalkan: ";
                int batalIdx; cin >> batalIdx; cin.ignore();
                
                if(batalIdx >= 1 && batalIdx <= jmlMobil) {
                    Service* tCancel = targetServis[batalIdx];
                    Service* tPrev = targetPrev[batalIdx];

                    Service* canceledService = dequeueService(tCancel, tPrev);
                    pushCanceled(canceledService);
                    saveToFile();
                    
                    cout << "*Servis " << canceledService->modelMobil << " telah dibatalkan*\n";
                }
            }
            cout << "Press any key to go back...\n";
            cin.get();
        }
        else if (pilihan == 4) {
            cout << "====== Undo Pembatalan ======\n";
            if(headCanceled == NULL || headCanceled->namaCustomer != namaUser) {
                cout << "Tidak ada histori pembatalan terakhir Anda yang bisa dikembalikan.\n";
            } else {
                Service* popServis = headCanceled;
                cout << "Model Mobil: " << popServis->modelMobil << "\n";
                cout << "Merek Mobil: " << popServis->merekMobil << "\n";
                cout << "Kendala: " << popServis->kendala << "\n";
                cout << "Montir: " << popServis->montir << "\n";

                cout << "Apakah anda ingin membooking kembali servis ini? (yes/no): ";
                string cJawab; getline(cin, cJawab);

                if(cJawab == "yes" || cJawab == "Yes") {
                    cout << "Apakah ingin di reschedule? input (-) jika tidak\n";
                    cout << "Tanggal Lama: " << popServis->tanggal << "\n";
                    cout << "Tanggal Baru: ";
                    string newTgl; getline(cin, newTgl);
                    
                    if(newTgl != "-") {
                        popServis->tanggal = newTgl;
                    }

                    popCanceled(); 
                    enqueueService(popServis);
                    saveToFile();
                    cout << "*Servis " << popServis->modelMobil << " telah dibooking kembali*\n";
                }
            }
            cout << "Press any key to go back...\n";
            cin.get();
        }
        else if (pilihan == 5) {
            riwayatCustomer(namaUser);
        }
    } while (pilihan != 6);
}

int main(){
    loadFromFile();
    loadCustomer();
    loadMontir();

    while(true){
        cout<<"\n====== Welcome To Garasi Suby ======\n";
        cout<<"Masukkan nama & Nomor Telepon\n";
        
        string namaInput;
        cout<<"Nama: "; getline(cin, namaInput);
        
        if(namaInput == "adminacces8008") {
            menuAdmin();
        } 
        else if (namaInput == "exit" || namaInput == "0") {
            break; 
        } 
        else {
            string noTelp;
            cout<<"No Telp: "; getline(cin, noTelp);
            
            if(cariCustomer(namaInput) == NULL) {
                tambahCustomer(namaInput, 0, "-", noTelp, "-");
                saveCustomer();
            }
            menuCustomer(namaInput, noTelp);
        }
    }
    return 0;
}