#include "construction.hh"

MyDetectorConstruction::MyDetectorConstruction()
{} 

MyDetectorConstruction::~MyDetectorConstruction()
{}

G4VPhysicalVolume *MyDetectorConstruction::Construct()
{
    G4NistManager *nist = G4NistManager::Instance();

    // Ar
    G4Isotope* iso_N14  = new G4Isotope("N14",  7,  14, 14.00307*g/mole);
    G4Isotope* iso_O16  = new G4Isotope("O16",  8,  16, 15.99491*g/mole);
    G4Isotope* iso_Ar40 = new G4Isotope("Ar40", 18, 40, 39.96238*g/mole);
    G4Element* elN_puro  = new G4Element("Nitrogenio_Puro", "N",  1);
    elN_puro->AddIsotope(iso_N14, 100.0*perCent);
    G4Element* elO_puro  = new G4Element("Oxigenio_Puro",  "O",  1);
    elO_puro->AddIsotope(iso_O16, 100.0*perCent);
    G4Element* elAr_puro = new G4Element("Argonio_Puro",   "Ar", 1);
    elAr_puro->AddIsotope(iso_Ar40, 100.0*perCent);
    G4double densidadeAr = 0.001225 * g/cm3;
    G4int numComponentesM_Ar = 3;
    G4Material* m_Ar = new G4Material("Ar_Atmosferico", densidadeAr, numComponentesM_Ar, kStateGas);
    m_Ar->AddElement(elN_puro,  0.756); // 75.6% Nitrogênio-14
    m_Ar->AddElement(elO_puro,  0.231); // 23.1% Oxigênio-16
    m_Ar->AddElement(elAr_puro, 0.013); //  1.3% Argônio-40

    // Minério de ferro
    G4double densidadeMinerio = 3.5 * g/cm3;
    G4int numComponentesMinerio = 5;
    G4Material* m_Ore = new G4Material("Minerio_de_Ferro", densidadeMinerio, numComponentesMinerio);
    G4Element* elFe = nist->FindOrBuildElement("Fe");
    G4Element* elO  = nist->FindOrBuildElement("O");
    G4Element* elSi = nist->FindOrBuildElement("Si");
    G4Element* elAl = nist->FindOrBuildElement("Al");
    G4Element* elMn = nist->FindOrBuildElement("Mn");
    m_Ore->AddElement(elFe, 0.60); // 60% Ferro
    m_Ore->AddElement(elO,  0.30); // 30% Oxigênio
    m_Ore->AddElement(elSi, 0.05); //  5% Silício
    m_Ore->AddElement(elAl, 0.04); //  4% Alumínio
    m_Ore->AddElement(elMn, 0.01); //  1% Manganês

    // Chumbo
    G4Isotope* iso_Pb208 = new G4Isotope("Pb208", 82, 208, 207.9766*g/mole);
    G4Isotope* iso_Pb207 = new G4Isotope("Pb207", 82, 207, 206.9759*g/mole);
    G4Isotope* iso_Pb206 = new G4Isotope("Pb206", 82, 206, 205.9744*g/mole);
    G4Isotope* iso_Pb204 = new G4Isotope("Pb204", 82, 204, 203.9730*g/mole);
    G4Element* elPb_Isotopico = new G4Element("Chumbo_Isotopico", "Pb", 4);
    elPb_Isotopico->AddIsotope(iso_Pb208, 52.4*perCent);
    elPb_Isotopico->AddIsotope(iso_Pb207, 22.1*perCent);
    elPb_Isotopico->AddIsotope(iso_Pb206, 24.1*perCent);
    elPb_Isotopico->AddIsotope(iso_Pb204,  1.4*perCent);
    G4double densidadeChumbo = 11.34 * g/cm3;
    G4int numComponentesM_Pb = 1;
    G4Material* m_Pb = new G4Material("Chumbo", densidadeChumbo, numComponentesM_Pb);
    m_Pb->AddElement(elPb_Isotopico, 1.0);

    // Aço carbono
    G4Material* m_Aco = new G4Material("Aco", 7.85 * g/cm3, 2);
    G4Element* elC  = nist->FindOrBuildElement("C");
    m_Aco->AddElement(elFe, 0.98);
    m_Aco->AddElement(elC,  0.02);

    // CsI
    G4Element* elI  = nist->FindOrBuildElement("I");
    G4Element* elCs = nist->FindOrBuildElement("Cs");
    G4Material *detetorMat = new G4Material("Iodeto de Césio", 4.51*g/cm3, 2);
    detetorMat->AddElement(elI, 1);
    detetorMat->AddElement(elCs, 1);

    // Plástico ABS
    G4Element* elH  = nist->FindOrBuildElement("H");
    G4Material *m_plastico = new G4Material("Plastico ABS", 1.04*g/cm3, 3);
    m_plastico->AddElement(elH, 0.08);
    m_plastico->AddElement(elC, 0.848);
    m_plastico->AddElement(elN_puro, 0.072);


    // Areia
    G4Material* m_areia = new G4Material("Areia", 2.65*g/cm3, 2);
    m_areia->AddElement(elSi, 1);
    m_areia->AddElement(elO, 2);


    // Carvão
    G4Material * m_carvao = new G4Material("Carvão", 0.85*g/cm3, 5);
    G4Element* elS = nist->FindOrBuildElement("S");
    m_carvao->AddElement(elC, 0.78);
    m_carvao->AddElement(elH, 0.05);
    m_carvao->AddElement(elO_puro, 0.13);
    m_carvao->AddElement(elN_puro, 0.02);
    m_carvao->AddElement(elS, 0.02);

    G4double energias_foton[] = {
        2.00*eV, 2.20*eV, 2.40*eV, 2.60*eV, 2.80*eV, 2.90*eV, 2.95*eV, // 2.95 eV é o seu pico (420 nm)
        3.00*eV, 3.10*eV, 3.20*eV, 3.40*eV, 3.60*eV, 3.80*eV, 4.00*eV
    };

    G4double rindexCsI[] = {1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8, 1.8};
    G4double rindexAr[] = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    G4double espectro_cintilacao[] = {
        0.01,    0.05,    0.15,    0.40,    0.75,    0.95,    1.00,
        0.95,    0.70,    0.45,    0.20,    0.08,    0.02,    0.00};

    G4double comprimento_absorcao[] = {
        1000.*mm, 1000.*mm, 1000.*mm, 1000.*mm, 900.*mm,  800.*mm,  750.*mm,
        700.*mm,  500.*mm,  300.*mm,  100.*mm,  10.*mm,   1.*mm,    0.1*mm};

    G4MaterialPropertiesTable *mptAr = new G4MaterialPropertiesTable();
    mptAr->AddProperty("RINDEX", energias_foton, rindexAr, 14);
    m_Ar->SetMaterialPropertiesTable(mptAr);

    G4MaterialPropertiesTable *mptCsI = new G4MaterialPropertiesTable();
    mptCsI->AddProperty("RINDEX", energias_foton, rindexCsI, 14);
    mptCsI->AddProperty("ABSLENGTH", energias_foton, comprimento_absorcao, 14);
    mptCsI->AddProperty("SCINTILLATIONCOMPONENT1", energias_foton, espectro_cintilacao, 14);

    mptCsI->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 4.0*us);
    mptCsI->AddConstProperty("SCINTILLATIONYIELD", 43080./MeV);
    mptCsI->AddConstProperty("RESOLUTIONSCALE", 1.0);

    detetorMat->SetMaterialPropertiesTable(mptCsI);

    // Co60
    G4Isotope *Co59 = new G4Isotope("Co59", 27, 59, 58.9332*g/mole);
    G4Element *elCo = new G4Element("Cobalto", "Co", 1);
    elCo->AddIsotope(Co59, 100*perCent);
    G4Material* fonteMat = new G4Material("Co59", 8.9*g/cm3, 1);
    fonteMat->AddElement(elCo, 1);



    G4RotationMatrix* rotCylinder = new G4RotationMatrix();
    rotCylinder->rotateZ(90*deg);





    // Caixa de ar
    G4Box *solidMundo = new G4Box("solidMundo", 250*cm, 250*cm, 250*cm);
    G4LogicalVolume *logicMundo= new G4LogicalVolume(solidMundo, m_Ar, "logicMundo");
    G4VPhysicalVolume *physMundo = new G4PVPlacement(0, G4ThreeVector(0,0,0), logicMundo, "physMundo", 0, false, 0, true);

    // Fonte de Co
    G4Tubs* solidFonte = new G4Tubs("solidFonte", 0*cm, 0.35*cm, 25*cm, 0*deg, 360*deg);
    G4LogicalVolume* logicFonte = new G4LogicalVolume(solidFonte, fonteMat, "logicFonte");
    new G4PVPlacement(rotCylinder, G4ThreeVector(0, 0, 0), logicFonte, "physFonte", logicMundo, false, 0, true);




    // Blindagem de chumbo
    G4Tubs* solidBlindagem = new G4Tubs("solidBlindagem", 0.35*cm, 8*cm, 25*cm, 0*deg, 360*deg);
    G4Box* solidRecorteBlindagem = new G4Box("solidRecorteBlindagem", 4.35*cm, 0.35*cm, 25*cm);
    G4SubtractionSolid* solidBlindagemFinal = new G4SubtractionSolid("solidBlindagemFinal", solidBlindagem, solidRecorteBlindagem, 0, G4ThreeVector(-4*cm, 0.0*cm, 0.0*cm));
    G4LogicalVolume* logicBlindagem = new G4LogicalVolume(solidBlindagemFinal, m_Pb, "logicBlindagem");
    new G4PVPlacement(rotCylinder, G4ThreeVector(0, 0, 0), logicBlindagem, "physBlindagem", logicMundo, false, 0, true);


    // Tampa superior blindagem
    G4Tubs* solidTampaSuperior = new G4Tubs("solidTampaSuperior", 0*cm, 8*cm, 8*cm, 0*deg, 360*deg);
    G4LogicalVolume* logicTampaSuperior = new G4LogicalVolume(solidTampaSuperior, m_Pb, "logicTampaSuperior");
    new G4PVPlacement(rotCylinder, G4ThreeVector(0, 0, 33*cm), logicTampaSuperior, "physTampaSuperior", logicMundo, false, 0, true);

    // Tampa inferior blindagem
    G4Tubs* solidTampaInferior = new G4Tubs("solidTampaInferior", 0*cm, 8*cm, 8*cm, 0*deg, 360*deg);
    G4LogicalVolume* logicTampaInferior = new G4LogicalVolume(solidTampaInferior, m_Pb, "logicTampaInferior");
    new G4PVPlacement(rotCylinder, G4ThreeVector(0, 0, -33*cm), logicTampaInferior, "physTampaInferior", logicMundo, false, 0, true);

    // Colimador de chumbo
    G4Tubs* solidColimadorBase = new G4Tubs("solidColimadorBase", 3.8*cm, 6.6*cm, 6.85*cm, 0*deg, 360*deg);
    G4Box* solidRecorte = new G4Box("solidRecorte", 3.8*cm, 3.0*cm, 3.8*cm);
    G4SubtractionSolid* solidColimadorFinal = new G4SubtractionSolid("solidColimadorFinal", solidColimadorBase, solidRecorte, 0, G4ThreeVector(4.8*cm, 0., 0.));
    G4LogicalVolume* logicColimador = new G4LogicalVolume(solidColimadorFinal, m_Pb, "logicColimador");
    new G4PVPlacement(rotCylinder, G4ThreeVector(0, 70*cm, 0), logicColimador, "physColimador", logicMundo, false, 0, true);

    // Disco de alumínio
    G4Tubs* solidDisco = new G4Tubs("solidDisco", 0*cm, 3.8*cm, 0.9*cm, 0*deg, 360*deg);
    G4LogicalVolume* logicDisco = new G4LogicalVolume(solidDisco, m_Aco, "logicDisco");
    new G4PVPlacement(rotCylinder, G4ThreeVector( 0, 70*cm, -3.4*cm), logicDisco, "physDisco", logicMundo, false, 0, true);

    // Clamping de alumínio
    G4Tubs* solidClamping = new G4Tubs("solidClamping", 0*cm, 3.8*cm, 14.55*cm, 0*deg, 360*deg);
    //G4SubtractionSolid* solidClampingFinal = new G4SubtractionSolid("solidClampingFinal", solidClamping, solidSiPM, 0, G4ThreeVector(0, 0, -14.5*cm));
    G4LogicalVolume* logicClamping = new G4LogicalVolume(solidClamping, m_Aco, "logicClamping");
    new G4PVPlacement(rotCylinder, G4ThreeVector(0, 70*cm, 17.05*cm), logicClamping, "physClamping", logicMundo, false, 0, true);


    // Detetor de CsI
    G4Tubs* solidDetetor = new G4Tubs("solidDetetor", 0*cm, 3.8*cm, 2.5*cm, 0*deg, 360*deg);
    G4LogicalVolume* logicDetetor = new G4LogicalVolume(solidDetetor, detetorMat, "logicDetetor");
    G4VPhysicalVolume* physDetetor = new G4PVPlacement(rotCylinder, G4ThreeVector(0, 70*cm, 0), logicDetetor, "physDetetor", logicMundo, false, 0, true);


    // Esteira de plastico
    G4Box *solidEsteira = new G4Box("solidEsteira", 25*cm, 0.05*cm, 75*cm);
    G4LogicalVolume *logicEsteira = new G4LogicalVolume(solidEsteira, m_plastico, "logicEsteira");
    new G4PVPlacement(0, G4ThreeVector(0, 13.55*cm,0), logicEsteira, "physEsteira", logicMundo, false, 0, true);

    // Tarugo
    G4double meia_altura_tarugo = 10.99*cm;
    G4double centro_tarugo = (13.6*cm + meia_altura_tarugo);
    G4Box *solidTarugo = new G4Box("solidTarugo", 10*cm, meia_altura_tarugo, 10*cm);
    G4LogicalVolume *logicTarugo = new G4LogicalVolume(solidTarugo, m_carvao, "logicTarugo");
    new G4PVPlacement(0, G4ThreeVector(0, centro_tarugo, 0), logicTarugo, "physTarugo", logicMundo, false, 0, true);




    // Placas SiPM
    G4ThreeVector posSiPM(0, 70*cm, 2.55*cm);

    // G4Box* solidSiPM1 = new G4Box("solidSiPM1", 3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM2 = new G4Box("solidSiPM2", 3*mm, 3*mm, 0.05*mm);

    // G4Box* solidSiPM3 = new G4Box("solidSiPM3", 3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM4 = new G4Box("solidSiPM4", 3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM5 = new G4Box("solidSiPM5", 3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM6 = new G4Box("solidSiPM6", 3*mm, 3*mm, 0.05*mm);

    // G4Box* solidSiPM7  = new G4Box("solidSiPM7",  3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM8  = new G4Box("solidSiPM8",  3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM9  = new G4Box("solidSiPM9",  3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM10 = new G4Box("solidSiPM10", 3*mm, 3*mm, 0.05*mm);

    // G4Box* solidSiPM11 = new G4Box("solidSiPM11", 3*mm, 3*mm, 0.05*mm);
    // G4Box* solidSiPM12 = new G4Box("solidSiPM12", 3*mm, 3*mm, 0.05*mm);

    // auto solidSiPM = new G4MultiUnion("ConjuntoSiPM");

    // G4Transform3D tr1(G4RotationMatrix(), G4ThreeVector(1.35*cm,  0.45*cm, 0));
    // G4Transform3D tr2(G4RotationMatrix(), G4ThreeVector(1.35*cm, -0.45*cm, 0));

    // G4Transform3D tr3(G4RotationMatrix(), G4ThreeVector(0.45*cm,  0.45*cm, 0));
    // G4Transform3D tr4(G4RotationMatrix(), G4ThreeVector(0.45*cm, -0.45*cm, 0));
    // G4Transform3D tr5(G4RotationMatrix(), G4ThreeVector(0.45*cm,  1.35*cm, 0));
    // G4Transform3D tr6(G4RotationMatrix(), G4ThreeVector(0.45*cm, -1.35*cm, 0));

    // G4Transform3D tr7(G4RotationMatrix(),  G4ThreeVector(-0.45*cm,  0.45*cm, 0));
    // G4Transform3D tr8(G4RotationMatrix(),  G4ThreeVector(-0.45*cm, -0.45*cm, 0));
    // G4Transform3D tr9(G4RotationMatrix(),  G4ThreeVector(-0.45*cm,  1.35*cm, 0));
    // G4Transform3D tr10(G4RotationMatrix(), G4ThreeVector(-0.45*cm, -1.35*cm, 0));

    // G4Transform3D tr11(G4RotationMatrix(), G4ThreeVector(-1.35*cm,  0.45*cm, 0));
    // G4Transform3D tr12(G4RotationMatrix(), G4ThreeVector(-1.35*cm, -0.45*cm, 0));

    // solidSiPM->AddNode(solidSiPM1, tr1);
    // solidSiPM->AddNode(solidSiPM2, tr2);

    // solidSiPM->AddNode(solidSiPM3, tr3);
    // solidSiPM->AddNode(solidSiPM4, tr4);
    // solidSiPM->AddNode(solidSiPM5, tr5);
    // solidSiPM->AddNode(solidSiPM6, tr6);

    // solidSiPM->AddNode(solidSiPM7,  tr7);
    // solidSiPM->AddNode(solidSiPM8,  tr8);
    // solidSiPM->AddNode(solidSiPM9,  tr9);
    // solidSiPM->AddNode(solidSiPM10, tr10);

    // solidSiPM->AddNode(solidSiPM11, tr11);
    // solidSiPM->AddNode(solidSiPM12, tr12);

    // solidSiPM->Voxelize();
    // logicSiPM = new G4LogicalVolume(solidSiPM, m_areia, "logicSiPM");
    // new G4PVPlacement(nullptr, G4ThreeVector(0, 0, -14.5*cm), logicSiPM, "physSiPM", logicClamping, false, 0);



    auto solidCelula = new G4Box("CelulaSiPM", 3*mm, 3*mm, 0.05*mm);
    logicCelula = new G4LogicalVolume(solidCelula, m_areia, "logicCelula");

    std::vector<G4ThreeVector> posicoes ={
        G4ThreeVector(1.35*cm,  0.45*cm, -14.5*cm),
        G4ThreeVector(1.35*cm, -0.45*cm, -14.5*cm),

        G4ThreeVector(0.45*cm,  0.45*cm, -14.5*cm),
        G4ThreeVector(0.45*cm, -0.45*cm, -14.5*cm),
        G4ThreeVector(0.45*cm,  1.35*cm, -14.5*cm),
        G4ThreeVector(0.45*cm, -1.35*cm, -14.5*cm),

        G4ThreeVector(-0.45*cm,  0.45*cm, -14.5*cm),
        G4ThreeVector(-0.45*cm, -0.45*cm, -14.5*cm),
        G4ThreeVector(-0.45*cm,  1.35*cm, -14.5*cm),
        G4ThreeVector(-0.45*cm, -1.35*cm, -14.5*cm),

        G4ThreeVector(-1.35*cm,  0.45*cm, -14.5*cm),
        G4ThreeVector(-1.35*cm, -0.45*cm, -14.5*cm)
        };

    for(size_t i=0; i<posicoes.size(); ++i){
        new G4PVPlacement(
            nullptr,
            posicoes[i],
            logicCelula,
            "physCelula",
            logicClamping,
            false,
            i,
            true
        );

    }


    return physMundo;
}

void MyDetectorConstruction::ConstructSDandField()
{

    // auto sipmSD = new meuDetectorSensivel("SiPM_SD");
    // G4SDManager::GetSDMpointer()->AddNewDetector(sipmSD);

    // SetSensitiveDetector(logicCelula, sipmSD);


    G4MultiFunctionalDetector* meuDetectorSensivel = new G4MultiFunctionalDetector("CristalCsI");
    G4SDManager::GetSDMpointer()->AddNewDetector(meuDetectorSensivel);

    G4VPrimitiveScorer* scorerEnergia = new G4PSEnergyDeposit("Energia");
    meuDetectorSensivel->RegisterPrimitive(scorerEnergia);

    // Garante a vinculação direta usando o ponteiro do volume lógico
    logicCelula->SetSensitiveDetector(meuDetectorSensivel);
}




