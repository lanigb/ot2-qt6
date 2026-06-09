/***************************************************************************
                          otindexedlistitem.h  -  description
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

#ifndef OTINDEXEDLISTITEM_H
#define OTINDEXEDLISTITEM_H


#include <QListWidgetItem>

/**A class derived from QListBoxText with an index
  *@author Alain Bertrand
  */

class OTIndexedListItem : public QListWidgetItem  {
public:
	OTIndexedListItem( int index, QListWidget* listbox,
                           const QString & text=QString() );
	~OTIndexedListItem();
    const int getIndex();
protected:
    int m_Index;
};

#endif
