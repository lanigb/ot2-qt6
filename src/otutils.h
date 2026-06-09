/***************************************************************************
                          otutils.h  -  description
                             -------------------
    begin                : sam avr 19 2003
    copyright            : (C) 2003 by Alain Bertrand
    email                : alainbe@free.fr
***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#ifndef OTUTILS_H
#define OTUTILS_H
#include <QImage>
#include <QObject>
#include <vector>
#include <QDateTime>
#include <QDate>
#include <QRect>
#include <QString>
#include <QSqlDatabase>
#include <QList>
#include <QDateTime>
class QComboBox;
// class QString;
class QProcess;
class QTimer;
class OTMainWindow;


/**A static class with sql utilities
 *@author Alain Bertrand
 */
#include <QString>

#if defined(Q_OS_MACX)
#include <ApplicationServices/ApplicationServices.h>
#endif


enum TSortTree {
  kSortTreeByName = 0,
  kSortTreeBySpeciesLName,
  kSortTreeBySpeciesCName,
  kSortTreeByDate
};

enum TSortEvent {
  kSortEventByTreeName = 0,
  kSortEventBySpeciesLName,
  kSortEventBySpeciesCName,
  kSortEventByDate
};

enum TSortPic {
  kSortPicByTitle = 0,
  kSortPicByFileName,
  kSortPicByRefName,
  kSortPicByDate
};

enum TSortPot {
  kSortPotByName = 0,
  kSortPotByPotter,
  kSortPotByDate
};

enum TViewEvent {
  kAllEvents = 0,
  kTodoEvents,
  kDoneEvents,
  kImminentEvents
};

enum TPicType {
  kUnknownPicType =0,
  kTreePicType = 1,
  kPotPicType,
  kSpeciesPicType,
  kStylePicType,
  kUserPicType,
  kKokufuPicType,
  kOtherPicType
};

enum TViewPic {
  kAllPics = 0,
  kTreePics,
  kPotPics
};

enum TViewPot {
  kAllPots = 0,
  kFreePots,
  kInUsePots
};

enum TEventKind {
  kPruning = 1,
  kStructuralPruning,
  kPotting,
  kLayering,
  kPinching,
  kGrafting,
  kDisease,
  kTreatment,
  kFertilization,
  kSale,
  kGift,
  kAccident,
  kJinShari,
  kWiring,
  kDefoliation,
  kDeath,
  kOther
};
enum TOriginType{
  kOPurchase=1,
  kOGift,
  kOLayering,
  kOYamadori,
  kOCutting,
  kOSeedling,
  kODerivation,
  kOOther
};
enum TDbType{
  kUndefined=1,
  kSqlite,
  kMySql
};
enum THistoryFilter{
  kFilterHistoryAll = 0,
  kFilterHistoryEvents,
  kFilterHistoryPictures
};

enum TRefreshListView{
  kTreeView =0,
  kPicView,
  kEventView,
  kPotView
};

enum TWizPageState{
  kStarting=0,
  kRunning,
  kFinished
};

/** a structure to keep the record of a period belonging to a particular tree- Used for the
    history of derived trees*/
struct OTTreePeriod{
  int treeId;
  QDate start;
  QDate end;
};

struct sImInfo{
    QString m_Path;
    QImage m_Orig;
    QImage m_Resized;
    QImage m_Thumb;
};

class OTUtils {
public:


  // Pointer to main window
  static OTMainWindow* getMainWindow();

  // Name or translation functions

  //species functions
  /** returns the name of the species id in the language lang*/
  static void getSpeciesCommonName(int spId, QString& name);
  /** returns the name of the species id in the language lang*/
  static void getSpeciesLatinName(int spId, QString& name);
  /** returns the name ( Latin (common) of the species spId*/
  static void getSpeciesFullName(int spId, QString& name);


  //tree functions
  /** returns the name of the tree whose id is treeId*/
  static void getTreeName(int myTreeId, QString& name);
  /** return the id of the tree whose name is name
      this function is written with the suppostion that all
      tree names are unique*/
  static int getTreeId( QString name);
  /** returns the species id of the tree treeId*/
  static int getSpeciesIdOfTree(int treeId);
  /** returns the latin species name of the tree treeId*/
  static void getLatinSpeciesOfTree(int treeId, QString& name);
  /** returns the common species name of the tree treeId*/
  static void getCommonSpeciesOfTree(int treeId, QString& name);
  /** returns the common species name of the tree treeId*/
  static void getFullSpeciesOfTree(int treeId, QString& name);
  /** returns the number of trees*/
  static int  getTreeNum(int id);
  /** build the list of the ancestors of a tree, the dates where each ancestor is valid
      and return the result in the QList of  OTTreePeriod given as argument*/
  static void buildTreeAncestors(QList<OTTreePeriod>& ancestors,int treeId);


  //pic functions
  static QString getPicName(int picId);
  /** returns the name of the refid (tree, pot or else)
      the parameters should be valid values obtained with a sql
      query */
  static  void getPicRefName(int picKind, int refId, QString& name);
  /* for update events*/
  static void getPicTargetAndType(int picId,int& tId, TPicType& type);
 

  /** returns the id & file_name of the default pic of the tree treeId*/
  static int getLastTreePic(int treeId, QString& file_name);
  /** returns the id of the default pic of the tree treeId*/
  static int getLastTreePicId(int treeId);
  /** returns the file_name of the last pic of the pot potId */
  static void getLastPotPic(int potId, QString& file_name);


  //miscellanous
  /** return the target Id of an event */
  static int getEventTarget(int eventId);
  /** returns the style of the tree */
  static void getStyle(int stId, QString& name, bool withOtherLang=false);
  /** returns the origin (as text) of the origin oId*/
  static void getOrigin(int oId, QString& name);
  /** returns the type of event*/
  static void getEventTypeName(int type,  QString& name);
  /** return the pot name*/
  static void getPotName(int pId,  QString& name);
  /** return the shape string*/
  static void getPotShape(int sId, QString& name);
  /** the the status string*/
  static void getStatusString(int sId, QString& name);
  /** closes if it exists the potevent corresponding to the tree treeId
      and opens an new potevent for the pot potid with the tree treeId
      and the starting date done_date*/
  static void generatePotEvent(int potId,int treeId,QString done_date);


  /** try to clean a string from caracter causing troubles with sql*/
  static void cleanString(QString& s);

  //set the datetime of a commit event
  static void setLastCommit();
  //  //i18n functions
  //     /** internationalization function. Uses the same data as the
  //         web based version of OTetsudai deprecated */
  //     static void getText(QString& french, QString& result);
  //     /** translate the date according to the choosen lang*/
  //     static void formatDate(QString& dbDate, QString& result);

   

  //combox box or menu functions
  /** insert the species items in a combo box*/
  static void insertSpeciesChoice(QComboBox* pBox);
  /** insert the style items (lang styleLang) in a combo box*/
  static void insertStyleChoice(QComboBox* pBox);
  /** insert the origin type items (lang lang) in a combo box*/
  static void insertOriginTypeChoice(QComboBox* pBox);
  /** insert the origin tree items in a combo box*/
  static void insertOriginTreeChoice(QComboBox* pBox);
  /** insert the type of tree in a combo box if (fromStart) insert
      the first row of the table*/
  static void insertTreeType(QComboBox* pBox, bool fromStart=true);
  /** insert the event type items in a combo box*/
  static void insertEventTypeChoice(QComboBox* pBox, bool forNavWidget=false);
  /** insert the avalaible pot items in a combo box*/
  static void insertPotChoice(QComboBox* pBox);
/** insert the all the  pots items in a combo box*/
  static void insertAllPotChoice(QComboBox* pBox);
  /** insert the photo types in a combo box*/
  static void insertPhotoTypeChoice(QComboBox* pBox, bool mustChoose=false);
  /** insert the pot shape in a combo box*/
  static void insertShapeChoice(QComboBox* pBox);
  /** update photo combox box according to the type of photo*/
  static void updatePhotoList(QComboBox* pBox, int photoType);
  /** insert the lang choice in a combo box*/
  static void insertLangChoice(QComboBox* pBox);




  //verification functions
  /**return true if the name of the tree is not already in use*/
  static bool checkFreeTreeName(QString name);
  /**return true if the filename of the pic is not already in use*/
  static bool checkFreeFileName(QString name);
  //lang prefs
  /** the currently used lang of the app*/
  static QString lang;
  /** the lang choosen by the user; most of the time empty*/
  static QString choosenLang;
  /** language for displaying styles*/
  static QString styleLang;



  //soft initialization
  /**This var is set to false when ot is launched, then the prefs
     are read. If it is still false, the dbConnect wizard is launched-This
     var must be set to true when db is connected and to false each time the
     db param are changed*/
  static bool dbConnected;
  /** Path pref enabled*/
  static bool pathPrefs;
  /**for graphic editor*/
  static bool helpApps;
  // version data
  static int prefVersion;
  static int dbVersion;

  //for checking when importing or exporting data
  static QDateTime exportedDate;
  static QDateTime lastCommitted;

  //path prefs
  /** use ini file */
  static bool useIniFile;
  /** img dir of the app*/
  static QString imDir;
  /** dir of thumbnails*/
  static QString thumbDir;
  /** incoming pic directory*/
  static QString picIncDir;
  /** dir where new pics are put after being copied in imDir*/
  static QString picOutDir;
  /** whether to use picIncDir*/
  static bool usePicIncDir;
  /** whether to use picOutDir*/
  static bool usePicOutDir;

  //main view prefs
  /**geometry of main view*/
  static QRect mainViewGeom;

  //tree view prefs
  /** number of tree to display*/
  static int treeNum;
  /** way of sorting */
  static int treeSort;
  /** type of tree to display*/
  static int treeType;
  /** value of start box*/
  static int treeStart;
  /** order asc or desc*/
  static bool treeAsc;

  //event view pref
  static int eventSort;
  /** type of event to display*/
  static int eventType;
  /** number of events to display*/
  static int eventNum;
  /** value of start box*/
  static int eventStart;
  /** order asc or desc*/
  static bool eventAsc;
  /** selected type of event*/
  static int eventKind;

  //pic view pref
  static int picSort;
  /** type of pic to display*/
  static int picType;
  /** number of pics to display*/
  static int picNum;
  /** value of start box*/
  static int picStart;
  /** order asc or desc*/
  static bool picAsc;

  //pot view pref
  static int potSort;
  /** type of pot to display*/
  static int potType;
  /** number of pots to display*/
  static int potNum;
  /** value of start box*/
  static int potStart;
  /** order asc or desc*/
  static bool potAsc;

  //picdisplay prefs
  static int picDisplayMaxHeight;
  static int topWidgetPicMaxHeight;

  //Helper applications
  static bool useGraphicEditor;
  static QString graphicEditor;

  //Db connection
  static TDbType dbType;
  static QString dbPath;
  static QString dbName;
  static QString userName;
  static QString hostName;
  static QString password;


  //resizing  prefs
  static int rwSize;
  static int rwTolerance;
  static int rSize1;
  static int rSize2;
  static int rSize3;
  static int rSize4;
  static int rSize5;
  static int rSize6;

  //Threading data
  static int coreNum;



#if defined(Q_OS_MACX)
  static void openFileWithFinder(QString path) { sendFileFinderEvent(path, kCoreEventClass, kAEOpenDocuments); }
  static void revealPicInFinder(int photoId) { sendPicFinderEvent(photoId, kAEMiscStandards, kAEMakeObjectsVisible); }
  static void openPicWithFinder(int photoId) { sendPicFinderEvent(photoId, kCoreEventClass, kAEOpenDocuments); }
private:
  static void sendFileFinderEvent(QString path, AEEventClass eventClass, AEEventID eventID);
  static void sendPicFinderEvent(int photoId, AEEventClass eventClass, AEEventID eventID);
#endif

private:
  OTUtils();
  ~OTUtils();
};

// class Q_EXPORT MD5Manager : public QObject {
// 	Q_OBJECT

// public:
// 	MD5Manager();
// 	~MD5Manager() { }

// 	QString md5Str;
// 	void start(const QString &filePath);

// public slots:
// 	void readFromStdout();
// 	void processExited();
// 	void processTimeout();

// signals:
// 	void finished( const QString & md5 );

// private:
// 	QProcess *proc;
// 	QTimer *timer;  // for timeout
// };

#endif
