#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>
#include <thread>
#include <string>
#include <fstream>

// スコアファイルを表示する関数
void show_saved_scores(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs) {
        std::cout << "スコアファイルが見つかりません。\n";
        return;
    }
    std::cout << "\n--- 保存されたスコア ---\n";
    std::string line;
    while (std::getline(ifs, line)) {
        std::cout << line << "\n";
    }
    std::cout << "----------------------\n";
}

// 入力が「はい」または「hai」か判定
bool is_yes(const std::string& s) {
    return s == "はい" || s == "hai";
}

// 入力が「いいえ」または「iie」か判定
bool is_no(const std::string& s) {
    return s == "いいえ" || s == "iie";
}

int main() {
    double total_score = 0.0;
    double high_score = 0.0; // 最高スコア
    int game_count = 0;
    std::string answer;

    do {
        // 1. ランダムな初期値生成
        std::random_device rd;
        std::mt19937 mt(rd());
        std::uniform_real_distribution<double> vdist(10.0, 30.0); // 初速度 10～30 m/s
        std::uniform_real_distribution<double> ddist(200.0, 800.0); // 駅までの距離 200～800 m
        std::uniform_real_distribution<double> tdist(20.0, 60.0); // 停車予定時刻 20～60 s

        double v0 = vdist(mt);
        double dist = ddist(mt);
        double t_goal = tdist(mt);

        std::cout << "初速度: " << v0 << " m/s\n";
        std::cout << "駅までの距離: " << dist << " m\n";
        std::cout << "停車予定時刻: " << t_goal << " 秒\n";

        // 2. ユーザー入力
        double t_brake, friction;
        std::cout << "ブレーキをかけ始める時刻[s]を入力: ";
        std::cin >> t_brake;
        std::cout << "ブレーキ（動摩擦）加速度[m/s^2]（例: 0.5～3.0）を入力: ";
        std::cin >> friction;

        // 3. ブレーキ開始までの移動
        double x_brake = v0 * t_brake;
        double v_brake = v0; // ブレーキ開始時の速度

        // 減速の様子を表示
        std::cout << "\n--- 減速の様子 ---\n";
        std::cout << "時刻[s]\t距離[m]\t速度[m/s]\n";
        double dt = 0.2; // 表示間隔（秒）
        double t = t_brake;
        double x = x_brake;
        double v = v_brake;

        while (v > 0) {
            std::cout << std::fixed << std::setprecision(2)
                << t << "\t" << x << "\t" << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(200)); // 0.2秒待つ

            // 次のステップ
            double a = -friction;
            double v_next = v + a * dt;
            if (v_next < 0) v_next = 0; // 負の速度にならないように
            double dx = v * dt + 0.5 * a * dt * dt;
            x += dx;
            v = v_next;
            t += dt;
        }

        // 4. ブレーキ後の停止までの時間と距離（正確な値で再計算）
        double t_stop = v_brake / friction;
        double x_stop = v_brake * t_stop - 0.5 * friction * t_stop * t_stop;

        // 5. 合計
        double total_time = t_brake + t_stop;
        double total_dist = x_brake + x_stop;
        // 6. 結果表示
        std::cout << "\n--- 結果 ---\n";
        std::cout << "停車した時刻: " << total_time << " 秒\n";
        std::cout << "停車した位置: " << total_dist << " m\n";
        std::cout << "駅との距離: " << std::abs(dist - total_dist) << " m\n";
        std::cout << "予定時刻との差: " << std::abs(t_goal - total_time) << " 秒\n";

        // 7. スコア計算（距離・時刻別の指数関数的減点方式）
        double dist_error = std::abs(dist - total_dist);
        double time_error = std::abs(t_goal - total_time);
        double dist_score = 50.0 * std::exp(-dist_error);
        double time_score = 50.0 * std::exp(-time_error);
        double score = dist_score + time_score;

        std::cout << "距離のスコア: " << dist_score << " 点\n";
        std::cout << "時刻のスコア: " << time_score << " 点\n";
        std::cout << "合計スコア: " << score << " 点\n";

        total_score += score;
        if (score > high_score) high_score = score; // 最高スコア更新
        game_count++;

        // 8. 続けるか確認
        std::cout << "\n次のゲームへ行きますか？(はい/いいえ): ";
        std::cin >> answer;
    } while (is_yes(answer));

    // 9. 集計結果表示
    if (game_count > 0) {
        std::cout << "\n--- 集計結果 ---\n";
        std::cout << "プレイ回数: " << game_count << "\n";
        std::cout << "合計スコア: " << total_score << "\n";
        std::cout << "平均スコア: " << (total_score / game_count) << "\n";
        std::cout << "最高スコア: " << high_score << "\n";
        // スコア保存の確認
        std::string save_answer;
        std::cout << "スコアを保存しますか？(はい/いいえ): ";
        std::cin >> save_answer;
        if (is_yes(save_answer)) {
            std::ofstream ofs("score.txt", std::ios::app); // 追記モード
            if (ofs) {
                ofs << "プレイ回数: " << game_count << "\n";
                ofs << "合計スコア: " << total_score << "\n";
                ofs << "平均スコア: " << (total_score / game_count) << "\n";
                ofs << "最高スコア: " << high_score << "\n";
                ofs << "--------------------------\n";
                ofs.close();
                std::cout << "スコアを score.txt に保存しました。\n";
            }
            else {
                std::cout << "スコアの保存に失敗しました。\n";
            }
        }
        // 集計結果表示の後などで
        std::string ref_answer;
        std::cout << "保存したスコアを参照しますか？(はい/いいえ): ";
        std::cin >> ref_answer;
        if (is_yes(ref_answer)) {
            show_saved_scores("score.txt");
        }
    }

    return 0;
}
