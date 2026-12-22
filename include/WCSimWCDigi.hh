#ifndef WCSimWCDigi_h
#define WCSimWCDigi_h 1

#include "WCSimEnumerations.hh"

#include "G4VDigi.hh"
#include "G4TDigiCollection.hh"
#include "G4Allocator.hh"
#include "G4ThreeVector.hh"
#include "G4LogicalVolume.hh"
#include "G4ios.hh"

#include <set>
#include <map>
#include <vector>

// for sort, find, count_if
#include <algorithm>
#include <utility>
//for less_equal, bind2nd,...
#include <functional>

class WCSimWCDigi : public G4VDigi
{

public:
  
  WCSimWCDigi();
  ~WCSimWCDigi();
  WCSimWCDigi(const WCSimWCDigi&);
  const WCSimWCDigi& operator=(const WCSimWCDigi&);
  int operator==(const WCSimWCDigi&) const;
  
  inline void* operator new(size_t);
  inline void  operator delete(void*);
  
  void Draw();
  void Print();

private:

  //PMT parameters
  G4int   tubeID;
  G4RotationMatrix rot;
  G4ThreeVector    pos;
  G4ThreeVector    orient;
  G4LogicalVolume* pLogV;
  G4String tubeType;//Added by B.Q for hybrid PMT configuration
  
  //'Gates' is a digit counter or specifies subevent
  //'TriggerTimes' specifies e.g. the subevent trigger time
  std::set<int> Gates; // list of gates that were hit  
  std::vector<double> TriggerTimes;

  //lists (meaning vector/map) of information for each hit/digit created on the PMT
  std::map<int,double> pe;   ///< Charge of each Digi
  std::map<int,double> time_presmear; ///< Time of each Digi, before smearing
  std::map<int,double> time; ///< Time of each Digi
  std::vector<G4double>  time_double; ///< Same information as "time" but stored in a vector for quick time sorting
  /** \brief IDs of the hits that make up this Digit (do not use for Hits)
   *
   * Stores the unique IDs of each photon making up a digit
   * Each digit can be made from multiple photons, therefore a vector is used
   * For example: 0:[3,4,6]; 1:[10,11,13,14]
   *  The first digit in the event is made of of photons 3,4,6;
   *  The second digit is made up of photons: 10,11,13,14
   */
  std::map<int, std::vector<int> > fDigiComp;
  std::map<int, G4int>             trackID;              ///< TrackID of the photon of the Hit (do not use for Digits)
  std::map<int, G4int>             parentSavedTrackID;   ///< Primary parent ID of the Hit (do not use for Digits)
  std::map<int, G4float>           photonStartTime;      ///< Primary parent ID of the Hit (do not use for Digits)
  std::map<int, G4float>           photonStartEnergy;    ///< Start energy of the photon of the Hit (do not use for Digits)
  std::map<int, G4float>           photonEndEnergy;      ///< End energy of the photon of the Hit (do not use for Digits)
  std::map<int, G4ThreeVector>     photonStartPos;       ///< Start point of the photon of the Hit (do not use for Digits)
  std::map<int, G4ThreeVector>     photonEndPos;         ///< End point of the photon of the Hit (do not use for Digits)
  std::map<int, G4ThreeVector>     photonStartDir;       ///< Start dir of the photon of the Hit (do not use for Digits)
  std::map<int, G4ThreeVector>     photonEndDir;         ///< End dir of the photon of the Hit (do not use for Digits)
  std::map<int, ProcessType_t>     photonCreatorProcess; ///< Process which created the photon of the Hit (Diego Costas)

  //integrated hit/digit parameters
  G4int                 totalPe;

  //parameters not actually used?
  G4int                 totalPeInGate;
  G4double         edep;
  static G4int     maxPe;

public:
  void RemoveDigitizedGate(G4int gate);
  
  inline void SetTubeID(G4int tube) {tubeID = tube;};
  inline void SetTubeType(G4String tube_type) {tubeType = tube_type;};

  inline void AddGate(int g,double t) { Gates.insert(g); TriggerTimes.push_back(t);}
  inline void SetPe(G4int gate,  G4double Q)      {pe[gate]     = Q;};
  inline void SetTime(G4int gate, G4double T)    {time[gate]   = T;};
  inline void SetPreSmearTime(G4int gate, G4double T)    {time_presmear[gate]   = T;};
  inline void SetTrackID(G4int gate, G4int track) { trackID[gate] = track; };
  inline void SetParentID(G4int gate, G4int parent) { parentSavedTrackID[gate] = parent; };
  inline void SetPhotonStartTime(G4int gate, G4float starttime) { photonStartTime[gate] = starttime; };
  inline void SetPhotonStartEnergy(G4int gate, G4float startenergy) { photonStartEnergy[gate] = startenergy; };
  inline void SetPhotonEndEnergy(G4int gate, G4float endenergy) { photonEndEnergy[gate] = endenergy; };
  inline void SetPhotonStartPos(G4int gate, const G4ThreeVector &position) { photonStartPos[gate] = position; };
  inline void SetPhotonEndPos(G4int gate, const G4ThreeVector &position) { photonEndPos[gate] = position; };
  inline void SetPhotonStartDir(G4int gate, const G4ThreeVector &direction) { photonStartDir[gate] = direction; };
  inline void SetPhotonEndDir(G4int gate, const G4ThreeVector &direction) { photonEndDir[gate] = direction; };
  inline void SetPhotonCreatorProcess(G4int gate, ProcessType_t creatorProcess) { photonCreatorProcess[gate] = creatorProcess; };

  // Add a digit number and unique photon number to fDigiComp
  inline void AddPhotonToDigiComposition(int digi_number, int photon_number){
    fDigiComp.at(digi_number).push_back(photon_number);
  }
  // Add a whole vector for one digit to fDigiComp. Clear input vector once added.
  void AddDigiCompositionInfo(std::vector<int> & digi_comp){
    const size_t size = fDigiComp.size();
    fDigiComp.emplace(size,digi_comp);
    digi_comp.clear();
  }

  inline G4int          GetTrackID(int gate)    { return trackID[gate];};
  inline G4int          GetParentID(int gate)    { return parentSavedTrackID[gate];};
  inline G4float        GetPhotonStartTime(int gate)    { return photonStartTime[gate];};
  inline G4float        GetPhotonStartEnergy(int gate)    { return photonStartEnergy[gate];};
  inline G4float        GetPhotonEndEnergy(int gate)    { return photonEndEnergy[gate];};
  inline G4ThreeVector  GetPhotonStartPos(int gate)    { return photonStartPos[gate];};
  inline G4ThreeVector  GetPhotonEndPos(int gate)    { return photonEndPos[gate];};
  inline G4ThreeVector  GetPhotonStartDir(int gate)    { return photonStartDir[gate];};
  inline G4ThreeVector  GetPhotonEndDir(int gate)    { return photonEndDir[gate];};
  inline ProcessType_t  GetPhotonCreatorProcess(int gate) { return photonCreatorProcess[gate];};
  inline G4double GetGateTime(int gate) { return TriggerTimes[gate];}
  inline G4int   GetTubeID() {return tubeID;};
  inline G4String   GetTubeType() {return tubeType;};
  inline G4ThreeVector GetPos(){ return pos;};
  inline G4ThreeVector GetOrientation(){ return orient;};
  inline G4RotationMatrix GetRot(){ return rot;};
  inline G4double GetPe(int gate)     {return pe[gate];};
  inline G4double GetTime(int gate)   {
    try {
      return time.at(gate);
    }
    catch (...) {
      G4cerr<<"Exception occurred while attempting to use WCSimWCDigi::GetTime to retrieve time for pe "
            << gate << " from map of times. The time map has "<<time.size()<<" entries:" << G4endl;
      for(std::map<int,double>::iterator time_element=time.begin(); time_element!=time.end(); time_element++){
        try{
          G4cerr << time_element->first << ": ";
          G4cerr << time_element->second << G4endl;
        }
        catch (...) {
          G4cerr << G4endl << "Exception reading map entry!!"<<G4endl;
          break;
        }
      }
      throw;
    }
  };
  inline std::map<int,double>::const_iterator GetTimeMapBegin() {return time.cbegin();}
  inline std::map<int,double>::const_iterator GetTimeMapEnd() {return time.cend();}
  inline G4double GetPreSmearTime(int gate)   {return time_presmear.at(gate);};
  std::vector<int> GetDigiCompositionInfo(int gate);
  inline std::map< int, std::vector<int> > GetDigiCompositionInfo(){return fDigiComp;}

  inline int NumberOfGates() { return Gates.size();}
  inline int NumberOfSubEvents() { return (Gates.size()-1);}
  inline bool HasHitsInGate(int number) { return (Gates.count(number)>0); }
  
  G4LogicalVolume* GetLogicalVolume() {return pLogV;};


  void SetEdep         (G4double de)                { edep = de; };
  void SetPos          (G4ThreeVector xyz)          { pos = xyz; };
  void SetOrientation  (G4ThreeVector xyz)          { orient = xyz; };
  void SetLogicalVolume(G4LogicalVolume* logV)      { pLogV = logV;}
  void SetRot          (G4RotationMatrix rotMatrix) { rot = rotMatrix; };
  G4int         GetTotalPe()    { return totalPe;};
  
  void SetMaxPe(G4int number = 0)  {maxPe   = number;};

  void AddPe(G4double hitTime)
  {
    // Increment the totalPe number
    totalPe++; 
        
    time_double.push_back(hitTime);
  }

  void SortHitTimes() {   sort(time_double.begin(),time_double.end()); }


  void SortDigiMapsByHitTime() {
    // Stable sort of the hits of this PMT by time. Replaces an insertion sort that was O(n^2) in the number
    // of photon hits on the PMT: on very bright events (TeV muons, ~1e5 photons on one PMT) it ran for days.
    // Same order as before (equal times keep their input order), so the output is unchanged.
    // Like the insertion sort, it assumes the maps hold keys 0..n-1; fDigiComp is sorted only when it has
    // as many entries as time (it is empty for photon hits).
    const int n = (int) time.size();
    if (n < 2) return;
    std::vector<double> t(n);
    std::vector<int> perm(n);
    for (int k = 0; k < n; ++k) { t[k] = time.at(k); perm[k] = k; }
    std::stable_sort(perm.begin(), perm.end(), [&t](int a, int b) { return t[a] < t[b]; });
    bool already_sorted = true;
    for (int k = 0; k < n && already_sorted; ++k) already_sorted = (perm[k] == k);
    if (already_sorted) return;
    PermuteMap(time, perm);
    PermuteMap(time_presmear, perm);
    PermuteMap(pe, perm);
    if (fDigiComp.size() == time.size()) PermuteMap(fDigiComp, perm);
    PermuteMap(trackID, perm);
    PermuteMap(parentSavedTrackID, perm);
    PermuteMap(photonStartTime, perm);
    PermuteMap(photonStartEnergy, perm);
    PermuteMap(photonEndEnergy, perm);
    PermuteMap(photonStartPos, perm);
    PermuteMap(photonEndPos, perm);
    PermuteMap(photonStartDir, perm);
    PermuteMap(photonEndDir, perm);
    PermuteMap(photonCreatorProcess, perm);
  }

  // m[k] = old m[perm[k]] for k = 0..n-1; a missing key gives a default value, as operator[] did before
  template <typename T>
  static void PermuteMap(std::map<int, T> &m, const std::vector<int> &perm) {
    const int n = (int) perm.size();
    std::vector<T> v(n);
    for (int k = 0; k < n; ++k) {
      typename std::map<int, T>::iterator it = m.find(perm[k]);
      if (it != m.end()) v[k] = it->second;
    }
    for (int k = 0; k < n; ++k) m[k] = std::move(v[k]);
  }
  
  void insertionSort(int a[], int array_size)
  {
    int i, j, index;
    for (i = 1; i < array_size; ++i)
      {
        index = a[i];
        for (j = i; j > 0 && a[j-1] > index; j--)
          a[j] = a[j-1];
        
        a[j] = index;
      }
  }


  G4double GetFirstHitTimeInGate(G4double low,G4double upevent)
  {
    G4double firsttime;
    std::vector<G4double>::iterator tfirst = time_double.begin();
    std::vector<G4double>::iterator tlast = time_double.end();

	std::vector<G4double>::iterator found =
		std::find_if(tfirst,tlast,
					 [&](const G4double& val) {
					   return val >= low && val <= upevent;
					 });
    if ( found != tlast ) {
      firsttime = *found; // first hit time
    }
    else {
      firsttime = -10000.; //error code.
    }
    //G4cout << "firsthit time " << firsttime << "\n";
    return firsttime;
  }

  // G. Pronost:	
  // Sort function by Hit Time (using first time, assuming hit time in a hit are sorted)
  struct SortFunctor_Hit {
    bool operator() (const WCSimWCDigi * const &a,
                     const WCSimWCDigi * const &b) const;
  };
};

typedef G4TDigiCollection<WCSimWCDigi> WCSimWCDigitsCollection;
extern G4Allocator<WCSimWCDigi> WCSimWCDigiAllocator;

inline void* WCSimWCDigi::operator new(size_t)
{
  void* aDigi;
  aDigi = (void*) WCSimWCDigiAllocator.MallocSingle();
  return aDigi;
}

inline void WCSimWCDigi::operator delete(void* aDigi)
{
  WCSimWCDigiAllocator.FreeSingle((WCSimWCDigi*) aDigi);
}

#endif
