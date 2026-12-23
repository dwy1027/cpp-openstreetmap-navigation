#pragma once

#include "MapaBase.h"
#include "CamiSolucio.h"
#include "Util.h"

class MapaSolucio : public MapaBase, public CamiSolucio
{
public:
	~MapaSolucio();
	void getPdis(std::vector<PuntDeInteresBase*>& pdis);
	void getCamins(std::vector<CamiBase*>& camins);
	void parsejaXmlElements(std::vector<XmlElement>& xmlElements);
private:
	void clearOwnedData();
	vector<CamiBase*> m_camins;
	vector<PuntDeInteresBase*> m_pdis;

};