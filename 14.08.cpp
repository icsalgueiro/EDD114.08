using System;
using System.Drawing;
using System.Linq;
using System.Windows.Forms;

namespace Bilheteria
{
    public partial class Form1 : Form
    {
        private bool[,] ocupacao = new bool[15, 40];

        public Form1()
        {
            InitializeComponent();
            CriarPoltronas();
            CriarBotaoFaturamento();
        }

        private void CriarPoltronas()
        {
            for (int i = 0; i < 15; i++)
            {
                for (int j = 0; j < 40; j++)
                {
                    Button poltrona = new Button();
                    poltrona.Text = $"{i + 1}-{j + 1}";
                    poltrona.Width = 40;
                    poltrona.Height = 30;
                    poltrona.Left = j * 42;
                    poltrona.Top = i * 32;
                    poltrona.Tag = (i, j);
                    poltrona.BackColor = Color.LightGreen;
                    poltrona.Click += ReservarPoltrona;
                    this.Controls.Add(poltrona);
                }
            }
        }

        private void CriarBotaoFaturamento()
        {
            Button btnFaturamento = new Button();
            btnFaturamento.Text = "Faturamento";
            btnFaturamento.Top = 15 * 32 + 20;
            btnFaturamento.Left = 10;
            btnFaturamento.Click += MostrarFaturamento;
            this.Controls.Add(btnFaturamento);

            Label lblFaturamento = new Label();
            lblFaturamento.Name = "lblFaturamento";
            lblFaturamento.Top = 15 * 32 + 60;
            lblFaturamento.Left = 10;
            lblFaturamento.Width = 300;
            this.Controls.Add(lblFaturamento);
        }

        private void ReservarPoltrona(object sender, EventArgs e)
        {
            Button btn = sender as Button;
            var (i, j) = ((int, int))btn.Tag;

            if (!ocupacao[i, j])
            {
                ocupacao[i, j] = true;
                btn.BackColor = Color.Red;
                MessageBox.Show($"Poltrona {i + 1}-{j + 1} reservada com sucesso!");
            }
            else
            {
                MessageBox.Show("Esta poltrona já está ocupada!");
            }
        }

        private void MostrarFaturamento(object sender, EventArgs e)
        {
            int lugaresOcupados = 0;
            double total = 0;

            for (int i = 0; i < 15; i++)
            {
                for (int j = 0; j < 40; j++)
                {
                    if (ocupacao[i, j])
                    {
                        lugaresOcupados++;
                        if (i < 5) total += 50;
                        else if (i < 10) total += 30;
                        else total += 15;
                    }
                }
            }

            var lbl = this.Controls.Find("lblFaturamento", true).FirstOrDefault() as Label;
            if (lbl != null)
                lbl.Text = $"Ocupados: {lugaresOcupados} | Bilheteria: R$ {total:F2}";
        }
    }
}