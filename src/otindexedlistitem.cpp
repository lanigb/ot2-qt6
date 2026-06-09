/***************************************************************************
                          otindexedlistitem.cpp  -  description
                             -------------------
    begin                : mer jui 30 2003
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

#include "otindexedlistitem.h"

OTIndexedListItem::OTIndexedListItem(int index,QListWidget* listbox,const QString & text)
    : QListWidgetItem(text, listbox,5 ) {//why 5 ? Why not ?
m_Index=index;
}
OTIndexedListItem::~OTIndexedListItem(){
}
const int OTIndexedListItem::getIndex() {
return m_Index;
}
