#include "pch.h"
#include "MapaSolucio.h"

using namespace std;

MapaSolucio::~MapaSolucio() {
	clearOwnedData();
}

void MapaSolucio::clearOwnedData() {
	for (vector<CamiBase*>::iterator it = m_camins.begin(); it != m_camins.end(); it++) {
		delete *it;
	}
	m_camins.clear();

	for (vector<PuntDeInteresBase*>::iterator it = m_pdis.begin(); it != m_pdis.end(); it++) {
		delete *it;
	}
	m_pdis.clear();
}

void MapaSolucio::getPdis(std::vector<PuntDeInteresBase*>& pdis) {
	for (vector<PuntDeInteresBase*>::iterator it = m_pdis.begin(); it != m_pdis.end(); it++) {
		pdis.push_back(*it);
	}
}

void MapaSolucio::getCamins(std::vector<CamiBase*>& camins) {
	//打印图形imprimir grafo
	
	for (vector<CamiBase*>::iterator it = m_camins.begin(); it != m_camins.end(); it++) {
		camins.push_back(*it);
	}
}

void MapaSolucio::parsejaXmlElements(std::vector<XmlElement>& xmlElements) {
	clearOwnedData();
	vector<pair<string, Coordinate>> refs;
	for (vector<XmlElement>::iterator it = xmlElements.begin(); it != xmlElements.end(); it++) {
		double lat = 0, lon = 0;
		if ((*it).id_element == "node") {
			//区分节点是餐厅还是商店
			int type = 0;
			for (int i = 0; i < (*it).fills.size(); i++) {
				if ((*it).fills[i].first == "tag") {
					std::pair<std::string, std::string> valorTag = Util::kvDeTag((*it).fills[i].second);
					if (valorTag.second == "restaurant") {
						type = 1;
					}
					else if (valorTag.first == "shop") {
						type = 2;
					}
				}
			}
			///////////////////////////////////////////////////
			switch (type) {
			case 1:
			{
				PuntDeInteresRestaurantSolucio* pdiR;
				pdiR = new PuntDeInteresRestaurantSolucio;
				Coordinate c;
				string name;
				string cuisine;
				string wheelchair;
				string amenity;
				for (int i = 0; i < (*it).atributs.size(); i++) {
					// 我们迭代直到找到我们需要的属性
					// 是在节点情况下，保存坐标到pdis
					if ((*it).atributs[i].first == "lat") {
						lat = stod((*it).atributs[i].second);
					}
					if ((*it).atributs[i].first == "lon") {
						lon = stod((*it).atributs[i].second);
					}
					c.lat = lat;
					c.lon = lon;
				}
				for (int i = 0; i < (*it).fills.size(); i++) {
					// 迭代评估所有作为标签的子部
					if ((*it).fills[i].first == "tag") {
						// 存储这个标签的值
						std::pair<std::string, std::string> valorTag = Util::kvDeTag((*it).fills[i].second);
						// 检查它是否是我们正在寻找的标签
						if (valorTag.first == "name") {
							name = valorTag.second;
						}
						else if (valorTag.first == "amenity") {
							amenity = valorTag.second;
						}
						else if (valorTag.first == "cuisine") {
							cuisine = valorTag.second;
						}
						else if (valorTag.first == "wheelchair") {
							wheelchair = valorTag.second;
						}
					}

				}
				if (name != "") {
					pdiR->setCoord(c);
					pdiR->setName(name);
					pdiR->setCuisine(cuisine);
					pdiR->setWheelChair(wheelchair);
					m_pdis.push_back(pdiR);
				}
				else {
					delete pdiR;
				}

				break;
			}
			case 2:
			{
				PuntDeInteresBotigaSolucio* pdiC;
				pdiC = new PuntDeInteresBotigaSolucio;
				bool isNode = false;
				Coordinate c;
				string name;
				string shop;
				string wheelchair;
				string opening_hours;
				for (int i = 0; i < (*it).atributs.size(); i++) {
					// 我们迭代直到找到我们需要的属性
					// 是在节点情况下，保存坐标到pdis
					if ((*it).atributs[i].first == "lat") {
						lat = stod((*it).atributs[i].second);
					}
					if ((*it).atributs[i].first == "lon") {
						lon = stod((*it).atributs[i].second);
					}
					c.lat = lat;
					c.lon = lon;
				}
				for (int i = 0; i < (*it).fills.size(); i++) {
					// 迭代评估所有作为标签的子部
					if ((*it).fills[i].first == "tag") {
						isNode = true;
						// 存储这个标签的值
						std::pair<std::string, std::string> valorTag = Util::kvDeTag((*it).fills[i].second);
						// 检查它是否是我们正在寻找的标签
						if (valorTag.first == "name") {
							name = valorTag.second;
						}
						else if (valorTag.first == "shop") {
							shop = valorTag.second;
						}
						else if (valorTag.first == "wheelchair") {
							wheelchair = valorTag.second;
						}
						else if (valorTag.first == "opening_hours") {
							opening_hours = valorTag.second;
						}
					}

				}
				if (isNode) {
					if (name != "") {
						pdiC->setWheelChair(wheelchair);
						pdiC->setCoord(c);
						pdiC->setName(name);
						pdiC->setOpeningHours(opening_hours);
						pdiC->setShop(shop);
						m_pdis.push_back(pdiC);
					}
					else {
						delete pdiC;
					}
				}
				else {
					delete pdiC;
				}
				break;
			}
			
			default:
				Coordinate c;
				string id;
				for (int i = 0; i < (*it).atributs.size(); i++) {
					// 我们迭代直到找到我们需要的属性
					// 是在节点情况下，保存坐标到pdis
					if ((*it).atributs[i].first == "id") {
						id = (*it).atributs[i].second;
					}
					if ((*it).atributs[i].first == "lat") {
						lat = stod((*it).atributs[i].second);
					}
					if ((*it).atributs[i].first == "lon") {
						lon = stod((*it).atributs[i].second);
					}
					c.lat = lat;
					c.lon = lon;
				}
				//vector<pair<string, vector<Coordinate>>> refs;
				bool isIn = false;
				for (vector<pair<string, Coordinate>>::iterator ite = refs.begin(); ite != refs.end(); ite++) {
					if ((*ite).first == id) {
						isIn = true;
					}
				}
				if (!isIn) {
					pair<string, Coordinate> ref;
					ref.first = id;
					ref.second = c;
					refs.push_back(ref);
				}

				break;
			}
		}
		bool isHighway = false;
		if ((*it).id_element == "way") {
			CamiSolucio* cs;
			cs = new CamiSolucio;
			vector<Coordinate> resultat;
			for (int i = 0; i < (*it).fills.size(); i++) {
				// 迭代评估所有作为标签的子部

				if ((*it).fills[i].first == "nd") {
					for (vector<pair<string, Coordinate>>::iterator ite = refs.begin(); ite != refs.end(); ite++) {

						if ((*it).fills[i].second[0].second == (*ite).first) {
							//if ((find(refs.begin(), refs.end(), (*ite).first)) != refs.end()) {
								resultat.push_back((*ite).second);
							//}
						}
					}
				}
				if ((*it).fills[i].first == "tag") {
					// 存储这个标签的值
					std::pair<std::string, std::string> valorTag =
						Util::kvDeTag((*it).fills[i].second);

					if (valorTag.first == "highway") {
						cs->setHighway(valorTag.second);
						isHighway = true;
						/*......................*/
					}
				}
			}
			if (isHighway) {
				cs->setCami(resultat);
				m_camins.push_back(cs);

			}
			else {
				delete cs;
			}
		}
	}
}
