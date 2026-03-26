#include "TH1F.h"
#include "TCanvas.h"
#include "TRandom.h"
#include "RooRealVar.h"
#include "RooDataSet.h"
#include "RooGaussian.h"
#include "RooPlot.h"

using namespace RooFit;

void gauss_fit() {
    // Создаем окно (холст), разделенное на 2 части
    TCanvas *c1 = new TCanvas("c1", "Gaussian Fit Example", 1000, 500);
    c1->Divide(2, 1);

    // ==========================================
    // ЧАСТЬ 1: Классическая гистограмма ROOT
    // ==========================================
    c1->cd(1); // Переходим в левую часть холста
    
    // Создаем гистограмму (100 бинов от -10 до 10)
    TH1F *hist = new TH1F("hist", "Standard Binned Histogram;x;Events", 10, -10, 10);

    // ==========================================
    // ЧАСТЬ 2: Подготовка данных для RooFit
    // ==========================================
    // Создаем переменную x (наблюдаемая величина)
    RooRealVar x("x", "Observable x", -10, 10);
    
    // Создаем пустой датасет для данных без бинов (Unbinned)
    RooDataSet data("data", "Unbinned dataset", RooArgSet(x));

    // Генерируем 10000 событий
    int nEvents = 10000;
    for (int i = 0; i < nEvents; i++) {
        // Генерируем Гаусс с истинными: Mean = 0.0, Sigma = 2.0
        double val = gRandom->Gaus(0.0, 2.0); 
        
        // 1. Заполняем гистограмму
        hist->Fill(val);

        // 2. Заполняем RooDataSet
        x.setVal(val);
        data.add(RooArgSet(x));
    }


    hist->Fit("gaus");
    // Рисуем обычную гистограмму
    hist->SetFillColor(kAzure+1);
    hist->Draw();

    // ==========================================
    // ЧАСТЬ 3: Unbinned Fit через RooFit
    // ==========================================
    c1->cd(2); // Переходим в правую часть холста

    // Задаем параметры фита: (Имя, Описание, Начальное значение, Мин, Макс)
    RooRealVar mean("mean", "Mean of Gaussian", 0.5, -5.0, 5.0);
    RooRealVar sigma("sigma", "Width of Gaussian", 1.0, 0.1, 5.0);

    // Создаем функцию плотности вероятности (PDF) — Гауссиан
    RooGaussian gauss("gauss", "Gaussian PDF", x, mean, sigma);

    // Осуществляем Unbinned Maximum Likelihood Fit
    // PrintLevel(-1) убирает лишний спам в терминале во время фита
    gauss.fitTo(data, PrintLevel(-1)); 

    // Отрисовка результатов RooFit
    // Создаем фрейм (система координат) для переменной x
    RooPlot *xframe = x.frame(Title("RooFit Unbinned Fit"));
    
    // Наносим точки данных
    data.plotOn(xframe);
    // Наносим линию фита
    gauss.plotOn(xframe, LineColor(kRed));
    // Выводим табличку с параметрами фита в правый верхний угол
    gauss.paramOn(xframe, Layout(0.55, 0.9, 0.9)); 

    // Рисуем фрейм
    xframe->Draw();
}
