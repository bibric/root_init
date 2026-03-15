#include <TCanvas.h>
#include <TH1D.h>
#include <TRandom3.h>
#include <TApplication.h>
#include <TStyle.h>

// Функция построения гистограммы и фитирования
void DrawGaussianHistogram()
{
    // Показывать параметры фита на графике
    gStyle->SetOptFit(1111);

    TRandom3 rng(0);

    // Гистограмма
    TH1D* h = new TH1D("h","Gaussian Distribution; x; Entries",100,-5,5);

    // Заполнение
    for(int i = 0; i < 10000; i++)
    {
        double x = rng.Gaus(0,1);
        h->Fill(x);
    }

    // Canvas
    TCanvas* c = new TCanvas("c","Gaussian Histogram",800,600);

    // Фит гауссом
    h->Fit("gaus");

    // Рисование
    h->Draw();

    c->Update();
}

int main(int argc, char** argv)
{
    TApplication app("app",&argc,argv);

    DrawGaussianHistogram();

    app.Run();

    return 0;
}
