<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>BOINC Distributed Computing</title>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;600;700&display=swap" rel="stylesheet">
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        
        body {
            font-family: 'Inter', sans-serif;
            background: linear-gradient(135deg, #0f0f23 0%, #1a1a3e 50%, #0f0f23 100%);
            min-height: 100vh;
            color: #e0e0e0;
            padding: 40px 20px;
        }

        .container { max-width: 900px; margin: 0 auto; }

        header {
            text-align: center;
            margin-bottom: 50px;
        }

        header h1 {
            font-size: 2.5rem;
            font-weight: 700;
            background: linear-gradient(90deg, #00d4ff, #7b2ff7);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
            margin-bottom: 10px;
        }

        header p {
            color: #888;
            font-size: 1rem;
        }

        .task-card {
            background: rgba(255, 255, 255, 0.03);
            border: 1px solid rgba(255, 255, 255, 0.08);
            border-radius: 16px;
            padding: 30px;
            margin-bottom: 25px;
            backdrop-filter: blur(10px);
            transition: transform 0.3s ease, box-shadow 0.3s ease;
        }

        .task-card:hover {
            transform: translateY(-5px);
            box-shadow: 0 20px 40px rgba(0, 0, 0, 0.3);
        }

        .task-header {
            display: flex;
            align-items: center;
            margin-bottom: 20px;
            padding-bottom: 15px;
            border-bottom: 1px solid rgba(255, 255, 255, 0.1);
        }

        .task-icon {
            width: 50px;
            height: 50px;
            border-radius: 12px;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 1.5rem;
            margin-right: 15px;
        }

        .task-icon.pi { background: linear-gradient(135deg, #ff6b6b, #ee5a24); }
        .task-icon.euler { background: linear-gradient(135deg, #4ecdc4, #44bd32); }
        .task-icon.axb { background: linear-gradient(135deg, #a55eea, #8854d0); }
        .task-icon.integral { background: linear-gradient(135deg, #ffa502, #ff7f50); }

        .task-title {
            font-size: 1.3rem;
            font-weight: 600;
            color: #fff;
        }

        .task-subtitle {
            font-size: 0.85rem;
            color: #666;
            margin-top: 3px;
        }

        .results-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 15px;
        }

        .result-item {
            background: rgba(0, 0, 0, 0.3);
            border-radius: 10px;
            padding: 15px 20px;
            border-left: 3px solid #00d4ff;
        }

        .result-item .worker-id {
            font-size: 0.75rem;
            color: #00d4ff;
            text-transform: uppercase;
            letter-spacing: 1px;
            margin-bottom: 8px;
        }

        .result-item .value {
            font-size: 0.95rem;
            color: #fff;
            font-family: 'Courier New', monospace;
            line-height: 1.5;
        }

        .no-results {
            color: #555;
            font-style: italic;
            padding: 20px;
            text-align: center;
        }

        .actions {
            text-align: center;
            margin-top: 40px;
        }

        .btn {
            display: inline-block;
            padding: 14px 35px;
            background: linear-gradient(90deg, #7b2ff7, #00d4ff);
            color: white;
            text-decoration: none;
            border-radius: 30px;
            font-weight: 600;
            font-size: 0.95rem;
            transition: transform 0.3s ease, box-shadow 0.3s ease;
        }

        .btn:hover {
            transform: scale(1.05);
            box-shadow: 0 10px 30px rgba(123, 47, 247, 0.4);
        }

        footer {
            text-align: center;
            margin-top: 50px;
            color: #444;
            font-size: 0.85rem;
        }
    </style>
</head>
<body>

<?php
if (isset($_GET['archive'])) {
    $timestamp = date('Y-m-d_H-i-s');
    $archiveDir = "archive/$timestamp";
    mkdir($archiveDir, 0777, true);
    foreach (glob("*/out*") as $file) {
        rename($file, "$archiveDir/" . str_replace('/', '_', $file));
    }
    header("Location: index.php");
    exit;
}
?>

<div class="container">
    <header>
        <h1>Examen Calcul de Înaltă Performanță - BOINC</h1>
        <p>Rezultatele calculelor distribuite</p>
    </header>

    <?php
    $tasks = [
        'pi_montecarlo_req' => ['title' => 'Calculul lui π', 'subtitle' => 'Metoda Monte Carlo', 'icon' => 'π', 'class' => 'pi'],
        'euler_req' => ['title' => 'Constanta lui Euler', 'subtitle' => 'Calculul lui e ≈ 2.71828', 'icon' => 'e', 'class' => 'euler'],
        'axb_req' => ['title' => 'Rezolvare Ax = b', 'subtitle' => 'Metoda Ulam-von Neumann', 'icon' => '∑', 'class' => 'axb'],
        'prime_finder_req' => ['title' => 'Căutare Numere Prime', 'subtitle' => 'Distribuită pe intervale', 'icon' => 'P', 'class' => 'integral']
    ];

    foreach ($tasks as $folder => $info):
        $results = glob("$folder/out_*");
    ?>
    <div class="task-card">
        <div class="task-header">
            <div class="task-icon <?php echo $info['class']; ?>"><?php echo $info['icon']; ?></div>
            <div>
                <div class="task-title"><?php echo $info['title']; ?></div>
                <div class="task-subtitle"><?php echo $info['subtitle']; ?></div>
            </div>
        </div>
        
        <?php if (empty($results)): ?>
            <div class="no-results">Nu există rezultate disponibile. Rulează workerii cu: make workers</div>
        <?php else: ?>
            <div class="results-grid">
                <?php foreach ($results as $file): ?>
                    <div class="result-item">
                        <div class="worker-id">Worker <?php echo str_replace($folder . '/out_', '', $file); ?></div>
                        <div class="value"><?php echo nl2br(htmlspecialchars(trim(file_get_contents($file)))); ?></div>
                    </div>
                <?php endforeach; ?>
            </div>
        <?php endif; ?>
    </div>
    <?php endforeach; ?>


</div>

</body>
</html>