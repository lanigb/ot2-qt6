/***************************************************************************
                          otutils.cpp  -  description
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

#include <QDebug>
#include <QSqlQuery>
#include <QComboBox>
#include <QProcess>
#include <QTimer>
#include <QCoreApplication>
#include <QEvent>


#include "otutils.h"
#include "otmainwindow.h"
#include "otapplication.h"
#include "otpothevent.h"

using std::vector;

OTUtils::OTUtils(){
}
OTUtils::~OTUtils(){
}


//soft init
bool OTUtils::dbConnected;
bool OTUtils::pathPrefs;
bool OTUtils::helpApps;

//version data
int OTUtils::prefVersion;
int OTUtils::dbVersion;

//Db connection
TDbType OTUtils::dbType;
QString OTUtils::dbPath;
QString OTUtils::dbName;
QString OTUtils::userName;
QString OTUtils::hostName;
QString OTUtils::password;
//for checking when importing or exporting data
QDateTime OTUtils::exportedDate;
QDateTime OTUtils::lastCommitted;

//lang
QString OTUtils::lang;
QString OTUtils::choosenLang;
QString OTUtils::styleLang;

//path
bool OTUtils::useIniFile;
QString OTUtils::imDir;
QString OTUtils::thumbDir;
QString OTUtils::picIncDir;
QString OTUtils::picOutDir;
bool OTUtils::usePicIncDir;
bool OTUtils::usePicOutDir;

//main view prefs
QRect  OTUtils::mainViewGeom;

//tree view prefs
int OTUtils::treeNum;
int OTUtils::treeSort;
int OTUtils::treeType;
int OTUtils::treeStart;
bool OTUtils::treeAsc;

//eventView prefs
int OTUtils::eventNum;
int OTUtils::eventSort;
int OTUtils::eventType;
int OTUtils::eventStart;
bool OTUtils::eventAsc;
int OTUtils::eventKind;

//pic View prefs
int OTUtils::picNum;
int OTUtils::picSort;
int OTUtils::picType;
int OTUtils::picStart;
bool OTUtils::picAsc;

//pot View prefs
int OTUtils::potNum;
int OTUtils::potSort;
int OTUtils::potType;
int OTUtils::potStart;
bool OTUtils::potAsc;

//picdisplay prefs
int OTUtils::picDisplayMaxHeight;
int OTUtils::topWidgetPicMaxHeight;

//Helper applications
//
bool OTUtils::useGraphicEditor;
QString OTUtils::graphicEditor;

//resizing  prefs
int OTUtils::rwSize;
int OTUtils::rwTolerance;
int OTUtils::rSize1;
int OTUtils::rSize2;
int OTUtils::rSize3;
int OTUtils::rSize4;
int OTUtils::rSize5;
int OTUtils::rSize6;

int OTUtils::coreNum;



void  OTUtils::getTreeName(int myTreeId, QString& name) {
  QString queryStr;
  name="";
  queryStr.setNum(myTreeId);
  queryStr="SELECT name from ttd_trees WHERE treeId="+queryStr;
  //qWarning(queryStr);
  QSqlQuery query(queryStr);
  if (query.next()){
    name = query.value(0).toString();
  }
}

void  OTUtils::getSpeciesCommonName(int spId, QString& name) {
  QString queryStr;
  name="";
  queryStr.setNum(spId);
  queryStr="SELECT "+ OTUtils::lang +" FROM ttd_species WHERE speciesId="
    +queryStr;
  QSqlQuery query(queryStr);
  if (query.next()){
    name=query.value(0).toString();
  }
}

void  OTUtils::getSpeciesLatinName(int spId, QString& name) {
  QString queryStr;
  name="";
  queryStr.setNum(spId);
  queryStr="SELECT genus,species,variety FROM ttd_species WHERE speciesId="+queryStr;
  QSqlQuery query(queryStr);
  if (query.next()){
    name=query.value(0).toString()+" "+query.value(1).toString()+" "
      +query.value(2).toString();
  }
}

void OTUtils::getSpeciesFullName(int spId, QString& name) {
  QString qStr;
  qStr.setNum(spId);
  qStr="SELECT  genus,species,variety, "+OTUtils::lang
    + " FROM ttd_species WHERE speciesId="+qStr;
  //qWarning(qStr);
  name="";
  QSqlQuery query;
  query.exec(qStr);
  if (query.next()){
    name=query.value(0).toString()+" "+query.value(1).toString()+" " +query.value(2).toString()+ "("+query.value(3).toString()+")";
  }
}

// void OTUtils::getText(QString& french, QString& result) {
//     QString qStr="SELECT "+OTUtils::lang+" FROM ttd_strings WHERE french='"+french+"'";
//     //qWarning(qStr);
//     result="";
//     QSqlQuery query;
//     if (query.exec(qStr)&& query.next()) {
//         result=query.value(0).toString();
//     } else {
//         //qWarning("unknown string");
//     }
// }


void  OTUtils::getStyle(int stId, QString& name, bool withOtherLang) {
  QString qStr;
  qStr.setNum(stId);
  name="";
  qStr="SELECT "+OTUtils::lang+", japanese FROM ttd_styles WHERE styleId="+qStr;
  QSqlQuery query;
  if (query.exec(qStr) && query.next()) {
    name=query.value(0).toString();
    if(withOtherLang)
      name+=" ("+query.value(1).toString()+")";
  } else {
    QString french("style non répertorié");
    // OTUtils::getText(french, name);
  }
}



int OTUtils::getLastTreePic(int treeId, QString& file_name) {
  QSqlQuery query;
  QString qStr;
  int picId=getLastTreePicId(treeId);
  qStr.setNum(picId);
  qStr="SELECT file_name FROM ttd_photos WHERE  photoId='"+qStr;
  qStr=qStr+"'  ORDER BY date DESC LIMIT 0,1";
  qWarning() << qStr;
  if ( query.exec(qStr)&&query.next()) {
    file_name=query.value(0).toString();
  } else {
    file_name="";
  }
  return picId;
}

int  OTUtils::getLastTreePicId(int treeId) {
  QString sql;
  QSqlQuery q, q1;
  int result;
  sql.setNum(treeId);
  sql="SELECT refpic FROM ttd_trees WHERE treeId='"+sql+"'";
  q.exec(sql);
  q.next();
  if (q.value(0).toInt()>0) {
    // refpic is not null
    result=q.value(0).toInt();
  } else {
    // no ref pic ; use the last one
    sql.setNum(treeId);
    sql="SELECT photoId FROM ttd_photos WHERE kind='1' and refId='"+sql;
    sql=sql+"' ORDER BY date DESC LIMIT 0,1";
    //qWarning() << "rrrrrrr"+ sql;
    if ( q1.exec(sql)&& q1.next() ) {

      result=q1.value(0).toInt();
    } else {
      result=-1;
    }
  }
  QString msg;
  msg.setNum(result);
  //qWarning() << " photoId " << msg;
  return result;
}

void OTUtils::getLastPotPic(int potId, QString& file_name) {
  QSqlQuery query;
  QString qStr;
  qStr.setNum(potId);
  qStr="SELECT file_name FROM ttd_photos WHERE kind='2' and refId='"+qStr;
  qStr=qStr+"' ORDER BY date DESC";
  ////qWarning(qStr);
  if ( query.exec(qStr)&& query.next()) {
    file_name=query.value(0).toString();
  } else {
    file_name="";
  }

}

void OTUtils::insertSpeciesChoice(QComboBox* pBox) {
  QSqlQuery query;
  QString species;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a species"),QVariant(-1));
  QString qStr="SELECT speciesId,genus,species,variety,"+OTUtils::lang+" FROM ttd_species ORDER BY genus,species,variety";
  if (query.exec(qStr)) {
    while (query.next()) {
      int spId=query.value(0).toInt();
      OTUtils::getSpeciesFullName(spId, species);
      //             species=query.value(1).toString()+" "+query.value(2).toString()+" "+
      //                     query.value(3).toString()+" ("+ query.value(4).toString()+")";
      pBox->addItem(species, QVariant(spId));
    }
  } else {
    //qWarning ("no species");
  }
}

void OTUtils::insertStyleChoice(QComboBox* pBox) {
  QString style, otherLang;
  QSqlQuery query;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a style"),QVariant(-1));
  QString lang=OTUtils::lang;
  otherLang = "japanese";
  // if (lang=="local") {
  // 		lang=OTUtils::lang;
  // 		otherLang = "japanese";
  // 	} else {
  // 		otherLang = OTUtils::lang;
  // 	}
  QString qStr="SELECT styleId,"+lang+","+otherLang+" FROM ttd_styles "+
    "ORDER BY " + lang;
  //qWarning() << qStr;
  if (query.exec(qStr)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      style=query.value(1).toString()+" ("+query.value(2).toString()+")";
      pBox->addItem(style, QVariant(stId));
    }
  } else {
    //qWarning ("no style in this lang");
  }
}

void  OTUtils::insertOriginTypeChoice(QComboBox* pBox) {
  QString originType;
  QSqlQuery query;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a origin type"),QVariant(-1));
  QString qStr="SELECT originId,"+OTUtils::lang+" FROM ttd_origins "+
    "ORDER BY " + OTUtils::lang;
  if (query.exec(qStr)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      originType=query.value(1).toString();
      pBox->addItem(originType, QVariant(stId));
    }
  } else {
    //qWarning ("no originType in this lang");
  }
}

void OTUtils::insertOriginTreeChoice(QComboBox* pBox) {
  QString originTree;
  QSqlQuery query;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a tree"), QVariant(-1));
  QString qStr="SELECT treeId,name FROM ttd_trees ORDER BY name";
  if (query.exec(qStr)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      originTree=query.value(1).toString();
      pBox->addItem(originTree, QVariant(stId));
    }
  } else {
    //qWarning ("no tree ");
  }
}

void OTUtils::insertTreeType(QComboBox* pBox, bool fromStart) {
  QString treeType;
  QSqlQuery query;
  pBox->clear();
  QString qStr="SELECT treeTypeId,"+OTUtils::lang+ " FROM ttd_treetypes ORDER BY treeTypeId";
  qWarning() << qStr;
  if (query.exec(qStr)) {
    if (!fromStart) {
      query.next();
    }
    while (query.next()) {
      treeType=query.value(1).toString();
      pBox->addItem(treeType);
    }
  } else {
    //qWarning ("no tree ");
  }
}

bool OTUtils::checkFreeTreeName(QString name) {
  QSqlQuery query;
  bool result=true;
  ////qWarning("is free?");
  QString sql="SELECT name FROM ttd_trees WHERE name='"+name+"'";
  ////qWarning(sql);
  query.exec(sql);
  if (query.next()){
    result=false;
  }
  return result;
}

bool OTUtils::checkFreeFileName(QString name) {
  QSqlQuery query;
  bool result=true;
  ////qWarning("is free?");
  QString sql="SELECT file_name FROM ttd_photos WHERE file_name='"+name+"'";
  ////qWarning(sql);
  query.exec(sql);
  if (query.next()){
    result=false;
  }
  return result;
}

void  OTUtils::insertEventTypeChoice(QComboBox* pBox, bool forNavWidget) {
  QString eventType;
  QSqlQuery query;
  pBox->clear();
  if (forNavWidget){
    pBox->addItem(QComboBox::tr("Any type"), QVariant(-1));
  } else {
    pBox->addItem(QComboBox::tr("Choose a event type"), QVariant(-1));
  }
  QString qStr="SELECT kindId,"+OTUtils::lang+" FROM ttd_eventtypes ORDER BY "+OTUtils::lang;
  if (query.exec(qStr)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      QString msg;
      msg.setNum(stId);
      eventType=query.value(1).toString();
      pBox->addItem(eventType, QVariant(stId));
      qWarning() << "event kind" << query.value(1).toString() << msg;
    }
  } else {
    //qWarning ("no event ");
  }
}

void OTUtils::insertPotChoice(QComboBox* pBox) {
  QString sql, potName;
  QSqlQuery query;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a pot"), QVariant(-1));
  pBox->addItem(QComboBox::tr("Undefined pot"), QVariant(-2));
  sql="SELECT ttd_pots.* FROM ttd_pots,ttd_potevents ";
  sql+="WHERE ttd_pots.potId =ttd_potevents.potId ";
  sql+=" AND (ttd_potevents.end_date ='0000-00-00'";
  sql+=" AND ttd_potevents.treeId IS NULL) ";
  //qWarning(sql);
  if (query.exec(sql)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      potName=query.value(2).toString();
      pBox->addItem(potName, QVariant(stId));
    }
  } else {
    //qWarning ("no event ");
  }
}

/** insert the all the  pots items in a combo box*/
 void OTUtils::insertAllPotChoice(QComboBox* pBox) {
  QString sql, potName;
  QSqlQuery query;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a pot"), QVariant(-1));
  sql="SELECT potId,name FROM ttd_pots WHERE 1";
  //qWarning(sql);
  if (query.exec(sql)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      potName=query.value(1).toString();
      pBox->addItem(potName, QVariant(stId));
    }
  } else {
    //qWarning ("no event ");
  }
}

int OTUtils::getSpeciesIdOfTree(int treeId) {
  QSqlQuery query;
  int result=-1;
  QString qStr;
  qStr.setNum(treeId);
  qStr="SELECT species FROM ttd_trees WHERE treeId='"+qStr+"'";
  if (query.exec(qStr)) {
    query.next();
    result=query.value(0).toInt();
  } else {
    //qWarning("unknown species or tree");
  }
  return result;
}

void OTUtils::getLatinSpeciesOfTree(int treeId, QString& name) {
  int spId=OTUtils::getSpeciesIdOfTree(treeId);
  getSpeciesLatinName(spId, name) ;
}

void OTUtils::getCommonSpeciesOfTree(int treeId, QString& name) {
  int spId=OTUtils::getSpeciesIdOfTree(treeId);
  getSpeciesCommonName(spId, name) ;
}

void OTUtils::getFullSpeciesOfTree(int treeId, QString& name) {
  int spId=OTUtils::getSpeciesIdOfTree(treeId);
  getSpeciesFullName(spId, name) ;
}

void OTUtils::getOrigin(int oId, QString& name) {
  QSqlQuery query;
  QString qStr;
  qStr.setNum(oId);
  qStr="SELECT "+OTUtils::lang+"  FROM ttd_origins WHERE originId='"+qStr+"'";
  ////qWarning(qStr);
  if (query.exec(qStr)) {
    query.next();
    name=query.value(0).toString();
    ////qWarning(name);
  } else {
    //qWarning("unknown origin");
  }
}

int OTUtils::getTreeId( QString name) {
  QSqlQuery query;
  int result=-1;
  QString qStr;
  qStr="SELECT treeId  FROM ttd_trees WHERE name='"+name+"'";
  if (query.exec(qStr)&& query.next()) {
    result=query.value(0).toInt();
    if (query.size()>1) {
      //qWarning(" it seems that there is more than one tree with this name!");
    }
  } else {
    //qWarning("no tree with this name");
  }
  return result;
}

int  OTUtils::getTreeNum(int id) {
  QSqlQuery query;
  QString sql;
  sql.setNum(id);
  int  result=0;
  sql="SELECT  number from ttd_trees WHERE treeId='"+sql+"'";
  if (query.exec(sql)&& query.next()) {
    result=query.value(0).toInt();
  } else {
    //qWarning("tree id no valid");
  }
  return result;
}

void  OTUtils::getEventTypeName(int type,  QString& name) {
  QString sql;
  QSqlQuery query;
  sql.setNum(type);
  sql="SELECT "+OTUtils::lang+" FROM ttd_eventtypes WHERE kindId='"+sql+"'";
  //qWarning(sql);
  if  (query.exec(sql)&& query.next()) {
    name=query.value(0).toString();
  }
}

void OTUtils::getPotName(int pId,  QString& name) {
  QString sql;
  sql.setNum(pId);
  QSqlQuery query;
  sql="SELECT name from ttd_pots WHERE potId='"+sql+"'";
  if (query.exec(sql)&& query.next()) {
    ;
    name=query.value(0).toString();
  }
}

/** First, tries to find a unfinished potEvent whose tree is treeId
    if it succeeds, the end_date of this event will be set to done_date,
    a new potEvent with no tree inside will be generated with start_date
    set to done_date for this pot.
    Then a potEvent will be updated for the new pot*/
void OTUtils::generatePotEvent(int potId,int treeId,QString done_date){
  //send new potevent for this pot
  OTAddPotHEvent* e =new OTAddPotHEvent(potId);
  QCoreApplication::postEvent(OTUtils::getMainWindow(),e);
  QString sql,  potEventId;
  QSqlQuery q, q1, q2;
  sql.setNum(treeId);
  sql="SELECT * FROM ttd_potevents WHERE end_date=\"0000-00-00\" AND treeId = '"+  sql+"'";
  if (q.exec(sql)) {
    qWarning() << sql;
    // the tree was in an indexed pot
    // first close this event
    q.next();
    sql="UPDATE ttd_potevents SET end_date=\""+done_date+"\" ";
    sql+=" WHERE potEventId='"+q.value(0).toString()+"'";
    qWarning() << sql;
    //$result=mysql_query($sql);
    if (!q1.exec(sql)) {
      //echo "cloture de l'evènement pot: echec ";
      //qWarning(sql);
    } else {
      OTUtils::setLastCommit();
      // create a new (free) potEvent
      sql="SELECT (MAX(potEventId)+1) FROM ttd_potevents";
      if ( q2.exec( sql ) ) {
	q2.next();
	potEventId.setNum( q2.value(0).toInt() );
	sql="INSERT INTO ttd_potevents ( potEventId,start_date,potId) ";
	sql+=" VALUES ('"+potEventId+"','"+done_date+"','"+q.value(1).toString()+"')";
	qWarning() << sql;
	if (!q1.exec(sql)){
	  //echo "ouverture d'un nouvel évènement pot: echec";
	  qWarning() << "ouverture d'un nouvel évènement pot: echec \n"+ sql;
	}else {
	  setLastCommit();
	}
      }

    }
  }
  //if($potId && !$this->getPotIsGeneric($potId)){
  //closes the free period of the pot
  QString msg, msg1;
  msg.setNum(potId);
  msg1.setNum(treeId);
  sql= "UPDATE ttd_potevents SET end_date=\""+done_date+"\" ";
  sql+=" WHERE  end_date=\"0000-00-00\" AND potId='"+msg+"' ";
  //qWarning(sql);
  if (!q.exec(sql)) {
    //echo "cloture de la periode libre du pot: echec";
    //echo "$sql";
  } else {
    // insert a new event for this pot
    sql="SELECT (MAX(potEventId)+1) FROM ttd_potevents";
    if ( q2.exec( sql ) ) {
      q2.next();
      potEventId.setNum( q2.value(0).toInt() );
      sql="INSERT INTO ttd_potevents (potEventId, start_date,potId,treeId) ";
      sql+=" VALUES ('"+potEventId+"','"+done_date+"','"+msg+"','"+msg1+"')";
      if (!q1.exec(sql)){
	qWarning("ouverture d'un nouvel évènement pot (2): echec");
	qWarning() << sql;
      } else {
	setLastCommit();
      }

    }
  }
}

void OTUtils::getPicRefName(int picKind, int refId,QString& name) {
  QString sql;
  sql.setNum(refId);
  QSqlQuery q;
  switch(picKind) {
  case  kTreePicType:
    sql="SELECT name FROM ttd_trees WHERE treeId=\""+sql+"\"";
    break;
  case kPotPicType:
    sql="SELECT name FROM ttd_pots WHERE potId=\""+sql+"\"";
    break;
  default:
    //qWarning( "no such pic type");
    name.setNum(refId);
    return;
  }
  q.exec(sql);
  q.next();
  name=q.value(0).toString();
}

void OTUtils::insertPhotoTypeChoice(QComboBox* pBox, bool mustChoose) {
  QString sql, potName;
  QSqlQuery query;
  pBox->clear();
  if ( mustChoose ) {
    pBox->addItem(QComboBox::tr("Choose a type"), QVariant(0));
  }else {
    pBox->addItem( QComboBox::tr( "all pictures" ), QVariant( 0 ) );
  }
  sql="SELECT typeId,"+OTUtils::lang+"  FROM ttd_phototypes";
  //qWarning(sql);
  if (query.exec(sql)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      potName=query.value(1).toString();
      pBox->addItem(potName, QVariant(stId));
    }
  } else {
    //qWarning ("no event ");
  }
}

void  OTUtils::insertShapeChoice(QComboBox* pBox) {
  QString sql, shapeName;
  QSqlQuery query;
  pBox->clear();
  pBox->addItem(QComboBox::tr("Choose a shape"), QVariant(-1));
  pBox->addItem( QComboBox::tr("Undefined" ), QVariant( -2 ) );
  sql="SELECT shapeId,"+OTUtils::lang+"  FROM ttd_potshapes";
  //qWarning(sql);
  if (query.exec(sql)) {
    while (query.next()) {
      int stId=query.value(0).toInt();
      shapeName=query.value(1).toString();
      pBox->addItem(shapeName, QVariant(stId));
    }
  } else {
    //qWarning ("no event ");
  }
}

void OTUtils::updatePhotoList(QComboBox* pBox, int photoType) {
  switch(photoType) {
  case  kTreePicType:
    insertOriginTreeChoice(pBox);
    pBox->setEnabled(true);
    break;
  case kPotPicType:
    insertAllPotChoice(pBox);
    pBox->setEnabled(true);
    break;
  default:
    pBox->addItem(QComboBox::tr("No reference"),QVariant(-1));
    pBox->setEnabled(false);
  }
}

void OTUtils::getPotShape(int sId, QString& name) {
  QSqlQuery q;
  QString sql;
  name="";
  if ( sId <=0 ) {
    name=QComboBox::tr( "Undefined" );
  } else {
    sql.setNum(sId);
    sql="SELECT "+OTUtils::lang+" FROM ttd_potshapes WHERE shapeId=\""+sql+"\"";
    //qWarning(sql);
    if (q.exec(sql)&& q.next()) {
      name=q.value(0).toString();
    }
  }
}

void OTUtils::getStatusString(int sId, QString& name) {
  QString sql;
  QSqlQuery q;
  name="";
  sql.setNum(sId);
  sql="SELECT "+OTUtils::lang+ " FROM ttd_treetypes WHERE treeTypeId=\""+sql+"\"";
  //qWarning(sql);
  if ( q.exec(sql)&& q.next()){
    name=q.value(0).toString();
  }
}

void OTUtils::cleanString(QString& s) {
  // to do : adapt this function to sqlite
  qWarning("cleaning string");
  QString after;
  after="\'";
  after="\'"+after;
  //qWarning(s);
  s=s.replace(QChar('\''),after);
  //  after="\"";
  //     after="\\"+after;
  //     s=s.replace(QChar('\"'),after);
  //     //qWarning(s);
  //     after="`";
  //     after="\\"+after;
  //     s=s.replace(QChar('`'),after);
  //qWarning() << " cleaned" +s;
}

void OTUtils::insertLangChoice(QComboBox* pBox) {
  pBox->clear();
  QSqlQuery q;
  QString sql="SELECT localValue FROM ttd_languages ORDER BY localValue";
  //qWarning(sql);
  q.exec(sql);
  int ind=1;
  while (q.next()) {
    pBox->addItem(q.value(0).toString());
    //qWarning("insert lang");
    //qWarning(q.value(0).toString());
    ind++;
  }
}
void OTUtils::buildTreeAncestors(QList<OTTreePeriod>& ancestors,int treeId){
  QString s,treeIdStr,originType;
  QDate start, end;
  OTTreePeriod period;
  QSqlQuery q;
  end=QDate::currentDate();
  treeIdStr.setNum(treeId);
  //    qWarning(s);
  do {
    s="SELECT origin_kind,origin_date,origin_tree FROM ttd_trees WHERE treeId=\""+treeIdStr+"\"";
    if (q.exec(s)){
      q.next();
      start=q.value(1).toDate();
      //qWarning() << "start " << start.toString();
      period.treeId=treeIdStr.toInt();
      period.start=start;
      period.end=end;
      //qWarning() << "end  " << end.toString();
      ancestors.append(period);
      //qWarning() << "treeId " << treeIdStr;
      end=start;
      treeIdStr=q.value(2).toString() ;
    } else {
      //qWarning("bad thing");
    }
  } while (q.value(0).toInt()==kODerivation);
}


void OTUtils::getPicTargetAndType(int picId,int& tId, TPicType& type){
  QString s;
  QSqlQuery q;
  s.setNum(picId);
  s="SELECT kind, refID FROM ttd_photos WHERE photoId='"+s+"'";
  qWarning("getPicTargetAndType");
  qWarning() << s;
  if (q.exec(s)){
    q.next();
    tId=q.value(1).toInt();
    QString msg;
    msg.setNum(tId);
    qWarning() << "tId = "+msg;
    type=(TPicType)q.value(0).toInt();
  } else {
    qWarning("Query failed in OTUtils::getPicTargetAndType");
  }
  qWarning("getPicTargetAndType-end");

}

#if defined(Q_OS_MACX)

// Based on Apple sample code : FinderLaunch

void OTUtils::sendFileFinderEvent(QString path, AEEventClass eventClass, AEEventID eventID) {
  CFStringRef pathRef=NULL;
  CFURLRef url=NULL;
  FSRef ref;
  AliasHandle targetAlias=NULL;
  AppleEvent theAEvent, theReply;
  AEAddressDesc fndrAddress;
  AEDescList targetListDesc;
  OSType fndrCreator='MACS';

  /* set up locals  */
  AECreateDesc(typeNull, NULL, 0, &theAEvent);
  AECreateDesc(typeNull, NULL, 0, &fndrAddress);
  AECreateDesc(typeNull, NULL, 0, &theReply);
  AECreateDesc(typeNull, NULL, 0, &targetListDesc);

  do {
    pathRef = CFStringCreateWithCString(NULL, path.toUtf8(), kCFStringEncodingUTF8);
    if(!pathRef) break;
    url = CFURLCreateWithFileSystemPath(NULL, pathRef, kCFURLPOSIXPathStyle, false);
    if(!url) break;
    if(!CFURLGetFSRef(url,&ref)) break;
    if(FSNewAlias(NULL, &ref, &targetAlias) != noErr)  break;

    /* create an AE targeting the finder */
    // Under 10.3, we might target the Finder using typeApplicationBundleID "com.apple.finder"
    if(AECreateDesc(typeApplSignature, (Ptr)&fndrCreator, sizeof(fndrCreator), &fndrAddress) != noErr)  break;
    if(AECreateAppleEvent(eventClass, eventID, &fndrAddress, kAutoGenerateReturnID, kAnyTransactionID, &theAEvent) != noErr)  break;
    /* create the list of files to open */
    if(AECreateList(NULL, 0, false, &targetListDesc) != noErr)  break;

    // we might use typeFileURL (help needed)
    HLock((Handle) targetAlias);
    if(AEPutPtr(&targetListDesc, 1, typeAlias, *targetAlias, GetHandleSize((Handle) targetAlias)) != noErr)  break;
    HUnlock((Handle) targetAlias);

    /* add the file list to the apple event */
    if(AEPutParamDesc(&theAEvent, keyDirectObject, &targetListDesc) != noErr)  break;
    /* send the event to the Finder */
    (void)AESend(&theAEvent, &theReply, kAENoReply, kAENormalPriority, kAEDefaultTimeout, NULL, NULL);

  } while(0);
  /* clean up and leave */
  AEDisposeDesc(&targetListDesc);
  AEDisposeDesc(&theAEvent);
  AEDisposeDesc(&fndrAddress);
  AEDisposeDesc(&theReply);
  if(targetAlias) DisposeHandle((Handle)targetAlias);
  if(url) CFRelease(url);
  if(pathRef) CFRelease(pathRef);
}

void OTUtils::sendPicFinderEvent(int photoId, AEEventClass eventClass, AEEventID eventID) {
  QSqlQuery q;
  QString sql,path;

  do {
    sql.setNum(photoId);
    sql="SELECT file_name FROM ttd_photos WHERE photoId='"+sql+"'";
    if ( !q.exec(sql)) break;
    q.next();
    path=OTUtils::imDir+q.value(0).toString();
    sendFileFinderEvent(path, eventClass, eventID);
  } while(0);
}



#endif /* Q_OS_MACX */

OTMainWindow* OTUtils::getMainWindow()
{
  OTApplication* app =dynamic_cast<OTApplication*>( QApplication::instance() );
  return app->otetsudaiqt;
}

int OTUtils::getEventTarget(int eventId){
  QString s;
  QSqlQuery q;
  int result=0;
  s.setNum(eventId);
  s="SELECT treeId FROM ttd_events WHERE eventId="+s;
  qWarning() << s;
  if (q.exec(s)){
    q.next();
    result=q.value(0).toInt();
  } else {
    qWarning("Can't find target Id of tree event");
  }
  return result;
} 

  //set the datetime of a commit event
void OTUtils::setLastCommit()
{
  OTUtils::lastCommitted=QDateTime::currentDateTime() ;
}
//pic functions
QString  OTUtils::getPicName(int picId){
  QString s, result;
  result="";
  QSqlQuery q;
  s.setNum(picId);
  s="SELECT file_name FROM ttd_photos WHERE photoId='"+s+"'"; 
  if ( q.exec(s)){
    q.next();
    result=q.value(0).toString();
  } else {
    qWarning("file name not found in OTUtils::getPicName");
  }
  return result;
}

// MD5Manager::MD5Manager() : QObject() {
//     proc = new QProcess( this );
//     timer = new QTimer( this );

//     connect( proc, SIGNAL(readyReadStdout()), this, SLOT(readFromStdout()) );
//     connect( proc, SIGNAL(processExited()), this, SLOT(processExited()) );
//     connect( timer, SIGNAL(timeout()), this, SLOT(processTimeout()) );
// }

// void MD5Manager::start(const QString &filePath) {
//     // md5 -q /path/to/the/file
//     md5Str = "";

//     proc->clearArguments();
//     proc->addArgument( "md5" );
//     proc->addArgument( "-q" );  // quiet : output only the md5 string
//     proc->addArgument( filePath );

//     if ( proc->start() ) {
//         timer->start(1000, true);
//     } else {
//         // error handling
//         md5Str = "";
//         emit finished( md5Str );
//     }
// }

// void MD5Manager::readFromStdout() {
//     // Read and process the data.
//     // Bear in mind that the data might be output in chunks.
//     md5Str += QString( proc->readStdout() );
// }

// void MD5Manager::processExited() {
//     timer->stop();
//     if(!proc->normalExit()) {
//         md5Str = "";
//     }
//     emit finished( md5Str );
// }

// void MD5Manager::processTimeout() {
//     proc->kill();
//     md5Str = "";
//     emit finished( md5Str );
// }
