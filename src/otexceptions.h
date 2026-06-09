/***************************************************************************
 *   Copyright (C) 2005 by A.Bertrand                                      *
 *   alainbe@free.fr                                                       *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/
#ifndef OTEXCEPTIONS_H
#define OTEXCEPTIONS_H

#include <exception>
#include <QString>
class fileException: public std::exception
{};

class localInstallationFolderErr : public fileException 
{};
class userCancel: public std::exception
{};

class OTDbErr: public std::exception
{};
class OTDbCorruptedErr: public OTDbErr
{};

class OTDbCantOpenErr :  public OTDbErr
{};

class OTDbCantInitErr : public OTDbErr
{};
class OTNoDbPathErr: public OTDbErr
{};
class OTDbMoreRecent: public OTDbErr
{};
class OTIncompatibleDb: public OTDbErr
{};
class OTCantUpdateDb: public OTDbErr
{};
class OTUnknowDbErr : public OTDbErr
{};

class OTDbHasOtherTablesErr : public OTDbErr
{};
class OTDbEmptyErr : public OTDbErr
{};
class OTDbFailedQueryErr:  public OTDbErr
{};

// class OTDbCantInitDataErr public OTDbErr
// {};

#endif
