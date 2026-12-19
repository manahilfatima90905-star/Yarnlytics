#include <sqlite3.h>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <limits>
#include <cctype>
using namespace std;
sqlite3* db;
void sql(string s){char* e=nullptr;if(sqlite3_exec(db,s.c_str(),nullptr,nullptr,&e)!=SQLITE_OK){string m=e?e:"SQL error";sqlite3_free(e);throw runtime_error(m);}}
string quote(string s){char* p=sqlite3_mprintf("%Q",s.c_str());string r=p;sqlite3_free(p);return r;}
string trim(string s){auto a=s.find_first_not_of(" \t\r\n");return a==string::npos?"":s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);}
string lower(string s){for(char &c:s)c=static_cast<char>(tolower(static_cast<unsigned char>(c)));return s;}
string ask(string p){cout<<p<<": ";string s;if(!getline(cin,s))throw runtime_error("End of input");return trim(s);}
string required(string p){while(cin){auto s=ask(p);if(!s.empty()&&s.size()<=200&&s.find('\0')==string::npos)return s;cerr<<"Enter nonempty text (max 200 characters).\n";}throw runtime_error("End of input");}
string choice(string p,initializer_list<string> opts){while(cin){auto s=lower(ask(p));for(auto x:opts)if(s==x)return s;cerr<<"Invalid choice; retry.\n";}throw runtime_error("End of input");}
double num(string p,double min=0,bool strict=true,double max=1e7){while(cin){string s=ask(p);try{size_t n;double v=stod(s,&n);if(n==s.size()&&isfinite(v)&&v<=max&&v>=min&&(!strict||v>min)&&(v==0||v>=1e-6))return v;}catch(exception&){}cerr<<"Invalid number; retry (range "<<min<<" to "<<max<<").\n";}throw runtime_error("End of input");}
string real(double x){if(!isfinite(x))throw runtime_error("Nonfinite result");ostringstream o;o<<setprecision(numeric_limits<double>::max_digits10)<<x;return o.str();}
string idkey(string p){while(cin){auto s=ask(p);try{size_t n;auto x=stoll(s,&n);if(n==s.size()&&x>0)return to_string(x);}catch(exception&){}cerr<<"ID must be a positive integer.\n";}throw runtime_error("End of input");}
using Row=vector<string>;
vector<Row> query(string s){vector<Row> r;sqlite3_stmt* st=nullptr;if(sqlite3_prepare_v2(db,s.c_str(),-1,&st,nullptr)!=SQLITE_OK)throw runtime_error(sqlite3_errmsg(db));int rc;while((rc=sqlite3_step(st))==SQLITE_ROW){Row a;for(int i=0;i<sqlite3_column_count(st);i++){auto p=sqlite3_column_text(st,i);a.push_back(p?(const char*)p:"");}r.push_back(a);}sqlite3_finalize(st);if(rc!=SQLITE_DONE)throw runtime_error(sqlite3_errmsg(db));return r;}
void show(vector<Row> rows){for(auto &r:rows){for(auto &s:r)cout<<s<<" | ";cout<<'\n';}}
double area(double d){string s=choice("Shape (rectangle/circle/tube)",{"rectangle","circle","tube"});double a=num("Width or diameter")*d;if(s=="circle")return acos(-1)*a*a/4;double b=num("Length")*d;if(s=="rectangle")return a*b;if(s=="tube")return acos(-1)*a*b;throw runtime_error("Unknown shape");}
// Feedback records are separate from the original reference data.
void feedback(){
 string key=idkey("Estimate ID"); auto rows=query("SELECT id FROM estimates WHERE id="+key);
 if(rows.empty()) throw runtime_error("Estimate not found");
 double actual=num("Actual grams");
 string consent=choice("Completed project with measured yarn usage? Add/update reference (yes/no)",{"yes","no"});
 if(consent!="yes" && consent!="no") throw runtime_error("Enter yes or no");
 string insert;
 if(consent=="yes"){
  string type=required("Project type"),mat=required("Material"),th=required("Thickness"),st=required("Stitch"),col=required("Colour");
  for(auto v:{type,mat,th,st,col}) if(v.find_first_not_of(" \t")==string::npos) throw runtime_error("Complete all fields");
  double hook=num("Hook mm"),w=num("Finished width or diameter cm"),l=num("Finished length cm");
  string shape=choice("Shape (rectangle/circle/tube)",{"rectangle","circle","tube"}); double ar=w*l;
  if(shape=="circle") ar=acos(-1)*w*w/4; else if(shape=="tube") ar=acos(-1)*w*l; else if(shape!="rectangle") throw runtime_error("Unknown shape");
  if(!isfinite(ar)||ar<=0||!isfinite(actual/ar)||actual/ar<0.00001||actual/ar>10) throw runtime_error("Invalid area or density");
  insert="INSERT OR REPLACE INTO learned_projects(estimate_id,project_type,yarn_material,yarn_thickness,stitch_type,yarn_colour,hook_size_mm,width_cm,length_cm,area_cm2,yarn_used_g,shape) VALUES("+key+","+quote(type)+","+quote(mat)+","+quote(th)+","+quote(st)+","+quote(col)+","+real(hook)+","+real(w)+","+real(l)+","+real(ar)+","+real(actual)+","+quote(shape)+")";
 }
 sql("BEGIN IMMEDIATE"); try{sql("UPDATE estimates SET actual_g="+real(actual)+" WHERE id="+key); if(insert.empty()) sql("DELETE FROM learned_projects WHERE estimate_id="+key); else sql(insert); sql("COMMIT");}catch(...){sql("ROLLBACK");throw;}
 cout<<"Feedback saved. Reference counts (original, user-reported): ";show(query("SELECT (SELECT count(*) FROM crochet_projects),(SELECT count(*) FROM learned_projects)"));
 show(query("SELECT count(actual_g),round(avg(abs(base_g-actual_g)/actual_g)*100,2) AS MAPE FROM estimates WHERE actual_g>0"));
}
void estimate(bool pattern){string unit=choice("Units (metric/imperial)",{"metric","imperial"});if(unit!="metric"&&unit!="imperial")throw runtime_error("Unknown units");double d=unit=="imperial"?2.54:1,g=unit=="imperial"?28.349523125:1;double a=area(d),base;string name=required("Project name");if(!pattern){double w=num("Swatch width")*d,h=num("Swatch height")*d;double used=num("Swatch yarn weight")*g;base=a/(w*h)*used;double correction=num("Stitch correction (1 for same stitch; otherwise measured ratio)");base*=correction;}else{string type=required("Reference project type"),mat=required("Material"),th=required("Thickness"),st=required("Stitch");double hook=num("Hook mm");auto rows=query("SELECT project_type,yarn_material,hook_size_mm,length_cm,width_cm,yarn_used_g,area_cm2,source FROM reference_projects WHERE lower(trim(yarn_thickness))="+quote(lower(th))+" AND lower(trim(stitch_type))="+quote(lower(st))+" AND length_cm>0 AND width_cm>0 AND yarn_used_g>0");vector<pair<double,double>> m;for(auto r:rows){double ar=stod(r[6]);if(!isfinite(ar)||ar<=0)continue;double score=(lower(trim(r[0]))!=lower(type)?3:0)+(lower(trim(r[1]))!=lower(mat)?2:0)+abs(stod(r[2])-hook)+.5*abs(log(ar/a));double density=stod(r[5])/ar;if(!isfinite(density)||density<=0)continue;if(r[7]!="original")score+=4;m.push_back({score,density});}sort(m.begin(),m.end());double sum=0,weights=0;size_t n=min<size_t>(5,m.size());if(!n)throw runtime_error("No matching records");for(size_t i=0;i<n;i++){double w=1/(1+m[i].first);sum+=w*m[i].second;weights+=w;}base=a*sum/weights;double lo=m[0].second,hi=lo;for(size_t i=0;i<n;i++){lo=min(lo,m[i].second);hi=max(hi,m[i].second);}cout<<"Reference spread (not a confidence interval), grams: "<<a*lo<<" to "<<a*hi<<"\n";if(n<3)cout<<"Warning: sparse reference data.\n";cout<<n<<" reference matches (original and/or user-reported); area scaling is approximate.\n";}
 double margin=num("Safety margin percent",0,false,100),bg=num("Skein weight")*g,bm=num("Skein metres"),price=num("Price per skein (0 to skip)",0,false);double total=base*(1+margin/100),balls=ceil(total/bg);if(!isfinite(base)||base<1e-6||!isfinite(total)||total>1e9||balls>1e9||!isfinite(total/bg*bm)||!isfinite(balls*price))throw runtime_error("Calculated result outside supported range");cout<<fixed<<setprecision(2)<<"Base g: "<<base<<"; buffered g: "<<total<<"; metres: "<<total/bg*bm<<"; skeins: "<<balls<<"; cost: "<<balls*price<<'\n';sql("INSERT INTO estimates(name,method,base_g,buffered_g,metres,skeins,cost) VALUES("+quote(name)+","+quote(pattern?"pattern":"swatch")+","+real(base)+","+real(total)+","+real(total/bg*bm)+","+real(balls)+","+real(balls*price)+")");}
void reversePlanner(){
 string mat=required("Material"),th=required("Thickness"),col=lower(ask("Colour (blank for any)"));
 double available=num("Available grams"),margin=num("Safety margin percent",0,false,100);
 auto rows=query("SELECT project_type,length_cm,width_cm,yarn_used_g,stitch_type,hook_size_mm,source FROM reference_projects WHERE lower(trim(yarn_material))="+quote(lower(mat))+" AND lower(trim(yarn_thickness))="+quote(lower(th))+(col.empty()?"":" AND lower(trim(yarn_colour))="+quote(col))+" AND yarn_used_g>0 AND length_cm>0 AND width_cm>0");
 struct Candidate{Row row;double need;};vector<Candidate> candidates;
 for(auto r:rows){double need=stod(r[3])*(1+margin/100);if(isfinite(need)&&need>0)candidates.push_back({r,need});}
 sort(candidates.begin(),candidates.end(),[&](const Candidate&a,const Candidate&b){bool af=a.need<=available,bf=b.need<=available;if(af!=bf)return af;return abs(available-a.need)<abs(available-b.need);});
 if(candidates.empty()){cout<<"No matching references. Try another material, thickness or colour.\n";return;}
 cout<<"Reference-based suggestions; actual consumption may vary. Dimensions in cm.\n";
 for(size_t i=0;i<min<size_t>(10,candidates.size());i++){auto c=candidates[i];cout<<fixed<<setprecision(2)<<i+1<<". "<<c.row[0]<<" | "<<c.row[1]<<" x "<<c.row[2]<<" | "<<c.row[4]<<" | hook "<<c.row[5]<<" mm | "<<c.row[6]<<" | required "<<c.need<<" g | "<<(c.need<=available?"FEASIBLE; leftover ":"NEEDS MORE; extra ")<<abs(available-c.need)<<" g\n";}
}
int main(int argc,char**argv){if(sqlite3_open_v2(argc>1?argv[1]:"YARNLYTICS.db",&db,SQLITE_OPEN_READWRITE,nullptr)!=SQLITE_OK){cerr<<"Cannot open database\n";return 1;}try{sql("PRAGMA foreign_keys=ON; PRAGMA busy_timeout=5000;");sql("CREATE TABLE IF NOT EXISTS estimates(id INTEGER PRIMARY KEY,name TEXT,method TEXT,base_g REAL,buffered_g REAL,metres REAL,skeins INTEGER,cost REAL,actual_g REAL,created TEXT DEFAULT CURRENT_TIMESTAMP);CREATE TABLE IF NOT EXISTS stash(id INTEGER PRIMARY KEY,material TEXT,thickness TEXT,colour TEXT,grams REAL CHECK(grams>=0));");sql("CREATE TABLE IF NOT EXISTS learned_projects(estimate_id INTEGER PRIMARY KEY REFERENCES estimates(id),project_type TEXT NOT NULL,yarn_material TEXT NOT NULL,yarn_thickness TEXT NOT NULL,stitch_type TEXT NOT NULL,yarn_colour TEXT NOT NULL,hook_size_mm REAL CHECK(hook_size_mm>0),width_cm REAL CHECK(width_cm>0),length_cm REAL CHECK(length_cm>0),area_cm2 REAL CHECK(area_cm2>0),yarn_used_g REAL CHECK(yarn_used_g>0),shape TEXT NOT NULL); CREATE VIEW IF NOT EXISTS reference_projects AS SELECT project_type,yarn_material,yarn_thickness,stitch_type,yarn_colour,hook_size_mm,width_cm,length_cm,width_cm*length_cm AS area_cm2,yarn_used_g,'original' AS source FROM crochet_projects UNION ALL SELECT project_type,yarn_material,yarn_thickness,stitch_type,yarn_colour,hook_size_mm,width_cm,length_cm,area_cm2,yarn_used_g,'user-reported' FROM learned_projects;");while(cin){try{string c=ask("\n1 Swatch | 2 Pattern | 3 Reverse | 4 History | 5 Feedback | 6 Add stash | 7 View stash | 8 Use stash | 0 Exit");if(c=="0")break;if(c=="1"||c=="2")estimate(c=="2");else if(c=="3")reversePlanner();else if(c=="4")show(query("SELECT * FROM estimates ORDER BY id DESC"));else if(c=="5")feedback();else if(c=="6"){string m=required("Material"),t=required("Thickness"),k=required("Colour");double g=num("Grams");sql("INSERT INTO stash(material,thickness,colour,grams) VALUES("+quote(m)+","+quote(t)+","+quote(k)+","+real(g)+")");}else if(c=="7")show(query("SELECT *,CASE WHEN grams<20 THEN 'LOW' ELSE 'OK' END FROM stash"));else if(c=="8"){string id=idkey("Stash ID");double g=num("Grams used");sql("UPDATE stash SET grams=grams-"+real(g)+" WHERE id="+id+" AND grams>="+real(g));cout<<(sqlite3_changes(db)?"Stock deducted":"Unknown ID or insufficient stock")<<'\n';}else cout<<"Invalid option\n";}catch(exception&e){cerr<<e.what()<<'\n';}}}catch(exception&e){cerr<<e.what()<<'\n';sqlite3_close(db);return 1;}sqlite3_close(db);return 0;}
