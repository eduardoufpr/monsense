// --- Como criar credenciais para o wifi ---
// EXEMPLO: inline WifiCredentials eduroam_credential("eduroam", "", "john.doe", "123");
//
// Pode criar varias e para configurar, apenas chamar uma credencial no setup() com:
//    WifiManager::GetWifiCredentials(eduroam_credential);
//    WifiManager::LoginWifi();

//WifiCredentials NOME_DA_CREDENCIAL("nome_wifi", "senha_wifi", "usuario", "senha_usuario");
inline WifiCredentials eduroam("eduroam", "", "john.doe", "123");